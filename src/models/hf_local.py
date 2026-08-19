"""
HuggingFace local model implementation.

Supports models in the benchmark, each with their own prompt
formatting strategy:

- chat_template:  DeepSeek-Coder, Qwen2.5-Coder-Instruct, Qwen2.5-Instruct, Llama-3.2
- hpc_instruct:   HPC-Coder-v2  (### Instruction / ### Response)

Special handling:
- DeepSeek-Coder requires trust_remote_code=True
- Llama-3.2 requires HF_TOKEN for gated access
"""

import logging
import time
from pathlib import Path
from typing import Any, Dict, Optional

import torch

from src.models.base import BaseModel, GenerationResult

logger = logging.getLogger("benchmark.models.hf_local")

# HPC-Coder-v2 instruct template (from model card).
_HPC_INSTRUCT_TEMPLATE = (
    "Below is an instruction that describes a task. "
    "Write a response that appropriately completes the request.\n\n"
    "### Instruction:\n{instruction}\n\n"
    "### Response:\n"
)

# Torch dtype mapping from config strings.
_DTYPE_MAP = {
    "float32": torch.float32,
    "float16": torch.float16,
    "bfloat16": torch.bfloat16,
}


def _sanitize_response(text: str) -> str:
    """Replace GPT-2/BPE byte-level representation characters with normal ASCII characters.

    - Ġ (U+0120) -> ' ' (space)
    - Ċ (U+010A) -> '\n' (newline)
    - ĉ (U+0109) -> '\t' (tab)
    """
    if not text:
        return text
    if "Ġ" in text:
        text = text.replace("Ġ", " ")
    if "Ċ" in text:
        text = text.replace("Ċ", "\n")
    if "ĉ" in text:
        text = text.replace("ĉ", "\t")
    return text


class HFLocalModel(BaseModel):
    """HuggingFace Transformers local inference model.

    Handles loading, prompt formatting, and generation for models
    in the benchmark.
    """

    def __init__(self, config: Dict[str, Any]) -> None:
        """Initialize the model from a config dictionary.

        Args:
            config: Model configuration from models.yaml.  Expected keys:
                - name, model_path, model_class, tokenizer_class
                - prompt_format, trust_remote_code, torch_dtype
                - max_tokens, temperature, top_p, do_sample, seed
        """
        self._name: str = config["name"]
        self._model_path: str = config["model_path"]
        self._prompt_format: str = config["prompt_format"]
        self._max_tokens: int = config.get("max_tokens", 2048)
        self._temperature: float = config.get("temperature", 0.0)
        self._top_p: float = config.get("top_p", 1.0)
        self._do_sample: bool = config.get("do_sample", False)
        self._seed: int = config.get("seed", 42)
        self._trust_remote_code: bool = config.get("trust_remote_code", False)

        dtype_str = config.get("torch_dtype", "bfloat16")
        self._torch_dtype = _DTYPE_MAP.get(dtype_str, torch.bfloat16)

        # Set deterministic seed.
        torch.manual_seed(self._seed)
        if torch.cuda.is_available():
            torch.cuda.manual_seed_all(self._seed)

        # Detect available device.
        self._device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
        if self._device.type == "cpu":
            self._torch_dtype = torch.float32

        # Load tokenizer.
        self._tokenizer = self._load_tokenizer(config)

        # Load model (device_map="auto" handles multi-GPU placement).
        self._model = self._load_model(config)
        self._model.eval()

        logger.info(
            "Loaded model '%s' on %s (dtype=%s, prompt_format=%s)",
            self._name, self._device, dtype_str, self._prompt_format,
        )

    def _load_tokenizer(self, config: Dict[str, Any]) -> Any:
        """Load the appropriate tokenizer based on config.

        Args:
            config: Model configuration dictionary.

        Returns:
            A HuggingFace tokenizer instance.
        """
        tokenizer_class_name = config.get("tokenizer_class", "AutoTokenizer")
        tokenizer_kwargs = config.get("tokenizer_kwargs", {})

        tokenizer = None
        if tokenizer_class_name == "GPT2Tokenizer":
            from transformers import GPT2Tokenizer

            # Custom vocab/merge files if specified.
            # If not provided, try loading from the model repo.
            vocab_file = tokenizer_kwargs.get("vocab_file")
            merges_file = tokenizer_kwargs.get("merges_file")

            if vocab_file and merges_file:
                tokenizer = GPT2Tokenizer(
                    vocab_file=vocab_file,
                    merges_file=merges_file,
                    model_input_names=["input_ids", "attention_mask"],
                )
            else:
                # Attempt to load from HF repo directly with fallback
                try:
                    tokenizer = GPT2Tokenizer.from_pretrained(
                        config["model_path"],
                        trust_remote_code=self._trust_remote_code,
                    )
                except Exception as e:
                    logger.warning(
                        "GPT2Tokenizer.from_pretrained failed for '%s': %s. Trying AutoTokenizer.",
                        config["model_path"], e,
                    )

        if tokenizer is None:
            from transformers import AutoTokenizer
            try:
                tokenizer = AutoTokenizer.from_pretrained(
                    config["model_path"],
                    trust_remote_code=self._trust_remote_code,
                )
            except Exception as e:
                logger.warning(
                    "AutoTokenizer.from_pretrained failed for '%s': %s. Falling back to default GPT2Tokenizer.",
                    config["model_path"], e,
                )
                from transformers import GPT2Tokenizer
                tokenizer = GPT2Tokenizer.from_pretrained("gpt2")

        # Ensure model_input_names is set safely
        if hasattr(tokenizer, "model_input_names") and not tokenizer.model_input_names:
            tokenizer.model_input_names = ["input_ids", "attention_mask"]

        # Ensure special tokens are set.
        if tokenizer.eos_token is None:
            tokenizer.eos_token = "<|endoftext|>"
        if tokenizer.pad_token is None:
            tokenizer.pad_token = tokenizer.eos_token

        return tokenizer

    def _load_model(self, config: Dict[str, Any]) -> Any:
        """Load the appropriate model class based on config.

        Args:
            config: Model configuration dictionary.

        Returns:
            A HuggingFace model instance.
        """
        model_class_name = config.get("model_class", "AutoModelForCausalLM")

        # Use device_map="auto" to shard across all available GPUs (and
        # overflow to CPU / disk when GPU VRAM is insufficient).  For
        # single-GPU setups that fit in memory this behaves identically
        # to the old explicit .to(device) path.
        dm = "auto" if self._device.type == "cuda" else None

        if model_class_name == "GPTNeoXForCausalLM":
            from transformers import GPTNeoXForCausalLM
            model = GPTNeoXForCausalLM.from_pretrained(
                config["model_path"],
                torch_dtype=self._torch_dtype,
                trust_remote_code=self._trust_remote_code,
                device_map=dm,
            )
        else:
            from transformers import AutoModelForCausalLM
            model = AutoModelForCausalLM.from_pretrained(
                config["model_path"],
                torch_dtype=self._torch_dtype,
                trust_remote_code=self._trust_remote_code,
                device_map=dm,
            )

        return model

    def _format_prompt(self, prompt: str) -> str:
        """Apply model-specific prompt formatting.

        Args:
            prompt: Raw prompt text from the benchmark.

        Returns:
            Formatted prompt string ready for tokenization.
        """
        if self._prompt_format == "chat_template":
            messages = [{"role": "user", "content": prompt}]
            return self._tokenizer.apply_chat_template(
                messages,
                tokenize=False,
                add_generation_prompt=True,
            )

        elif self._prompt_format == "hpc_instruct":
            return _HPC_INSTRUCT_TEMPLATE.format(instruction=prompt)

        else:  # completion
            return prompt

    @torch.no_grad()
    def generate(self, prompt: str) -> GenerationResult:
        """Generate a response for the given prompt.

        Args:
            prompt: Raw prompt text.

        Returns:
            GenerationResult with the model's response and timing info.
        """
        formatted_prompt = self._format_prompt(prompt)

        # When device_map="auto" is used, different layers may live on
        # different GPUs.  Send inputs to the device of the model's first
        # parameter so the embedding layer can process them; Accelerate
        # takes care of moving activations between devices after that.
        target_device = next(self._model.parameters()).device
        inputs = self._tokenizer(
            formatted_prompt,
            return_tensors="pt",
            padding=False,
            truncation=True,
        ).to(target_device)

        # Pop token_type_ids if present (GPTNeoX does not accept token_type_ids)
        if "token_type_ids" in inputs:
            inputs.pop("token_type_ids")

        prompt_length = inputs["input_ids"].shape[1]
        if prompt_length == 0:
            raise ValueError(f"Tokenizer returned empty input_ids for model '{self._name}'")

        # Build generation kwargs.
        gen_kwargs: Dict[str, Any] = {
            "max_new_tokens": self._max_tokens,
            "do_sample": self._do_sample,
            "pad_token_id": self._tokenizer.pad_token_id,
        }

        if self._do_sample:
            gen_kwargs["temperature"] = self._temperature
            gen_kwargs["top_p"] = self._top_p

        start_time = time.perf_counter()
        output_ids = self._model.generate(**inputs, **gen_kwargs)
        generation_time = time.perf_counter() - start_time

        # Decode only the generated tokens (strip the prompt).
        generated_ids = output_ids[0][prompt_length:]
        response_text = self._tokenizer.decode(
            generated_ids, skip_special_tokens=True
        )

        # Sanitize BPE byte-level characters (Ġ -> space, Ċ -> newline, ĉ -> tab)
        response_text = _sanitize_response(response_text)

        # Strip extra instruction turns if model generated past its response
        if self._prompt_format == "hpc_instruct":
            if "### Instruction:" in response_text:
                response_text = response_text.split("### Instruction:")[0]
            if "### Response:" in response_text:
                response_text = response_text.split("### Response:")[0]

        response_text = response_text.strip()
        output_tokens = len(generated_ids)

        logger.info(
            "Generated %d tokens in %.2fs for model '%s'",
            output_tokens, generation_time, self._name,
        )

        return GenerationResult(
            response=response_text,
            generation_time=generation_time,
            prompt_tokens=prompt_length,
            output_tokens=output_tokens,
        )

    def get_name(self) -> str:
        """Return the model's display name."""
        return self._name

    def cleanup(self) -> None:
        """Release GPU memory and model resources."""
        logger.info("Cleaning up model '%s'", self._name)
        del self._model
        del self._tokenizer
        if torch.cuda.is_available():
            torch.cuda.empty_cache()
