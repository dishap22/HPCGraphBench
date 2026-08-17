"""
OpenAI-compatible API model implementation.

Supports any provider that exposes an OpenAI-compatible REST endpoint,
including:

    Provider      | Base URL                              | Free tier
    ─────────────────────────────────────────────────────────────────
    Groq          | https://api.groq.com/openai/v1        | Yes (no CC)
    DeepSeek      | https://api.deepseek.com/v1           | Trial credits
    OpenRouter    | https://openrouter.ai/api/v1          | Pay-as-you-go

Free models available on Groq (no credit card required):
    - qwen/qwen3.8-27b          (Qwen 3.8 – coding + reasoning)
    - llama-4-scout-17b-16e-instruct  (Meta Llama 4 Scout)
    - llama-3.3-70b-versatile   (Meta Llama 3.3)

Required environment variable (set the correct one for your provider):
    GROQ_API_KEY       — from https://console.groq.com/keys
    DEEPSEEK_API_KEY   — from https://platform.deepseek.com/api_keys
    OPENROUTER_API_KEY — from https://openrouter.ai/keys

Config keys (models.yaml):
    type:        openai_api
    model_path:  <provider model id, e.g. qwen/qwen3.8-27b>
    api_base:    <provider base URL>
    api_key_env: <name of environment variable holding the key>
    max_tokens:  maximum output tokens  (default: 2048)
    temperature: sampling temperature   (default: 0.2)
    top_p:       nucleus sampling       (default: 0.95)
"""

import logging
import os
import time
from typing import Any, Dict

from src.models.base import BaseModel, GenerationResult

logger = logging.getLogger("benchmark.models.openai_api")


class OpenAIAPIModel(BaseModel):
    """OpenAI-compatible API model wrapper.

    Uses the `openai` Python client (pip install openai) pointed at
    whichever base URL is configured — works with Groq, DeepSeek, and
    any other provider that mirrors the OpenAI Chat Completions API.
    """

    def __init__(self, config: Dict[str, Any]) -> None:
        """Initialise the API client.

        Args:
            config: Model configuration from models.yaml.
        """
        self._name: str = config["name"]
        self._model_id: str = config["model_path"]
        self._max_tokens: int = config.get("max_tokens", 2048)
        self._temperature: float = config.get("temperature", 0.2)
        self._top_p: float = config.get("top_p", 0.95)
        self._api_base: str = config.get("api_base", "https://api.groq.com/openai/v1")

        # Resolve API key from env var named in config, or a direct value.
        key_env = config.get("api_key_env", "GROQ_API_KEY")
        api_key = config.get("api_key") or os.environ.get(key_env, "")
        if not api_key:
            raise EnvironmentError(
                f"API key not found. Set the {key_env!r} environment variable. "
                f"(Configured api_base: {self._api_base})"
            )

        try:
            import openai as _openai
        except ImportError:
            raise ImportError(
                "openai package is not installed. Run: pip install openai"
            )

        self._client = _openai.OpenAI(api_key=api_key, base_url=self._api_base)

        logger.info(
            "Initialised OpenAI-compatible API model '%s' "
            "(model_id=%s, base=%s)",
            self._name, self._model_id, self._api_base,
        )

    def generate(self, prompt: str) -> GenerationResult:
        """Generate a response via the OpenAI-compatible Chat Completions API.

        Args:
            prompt: Raw prompt text (sent as a single user message).

        Returns:
            GenerationResult with the model's response and timing info.
        """
        messages = [{"role": "user", "content": prompt}]

        start_time = time.perf_counter()
        response = self._client.chat.completions.create(
            model=self._model_id,
            messages=messages,
            max_tokens=self._max_tokens,
            temperature=self._temperature,
            top_p=self._top_p,
        )
        generation_time = time.perf_counter() - start_time

        response_text = response.choices[0].message.content or ""

        # Extract token counts.
        prompt_tokens = None
        output_tokens = None
        if response.usage:
            prompt_tokens = response.usage.prompt_tokens
            output_tokens = response.usage.completion_tokens

        logger.info(
            "API model '%s' generated %s tokens in %.2fs",
            self._model_id,
            output_tokens if output_tokens is not None else "?",
            generation_time,
        )

        return GenerationResult(
            response=response_text,
            generation_time=generation_time,
            prompt_tokens=prompt_tokens,
            output_tokens=output_tokens,
        )

    def get_name(self) -> str:
        """Return the model's display name."""
        return self._name

    def cleanup(self) -> None:
        """No persistent resources to release for API models."""
        logger.info("Cleanup called for API model '%s' (no-op)", self._name)
