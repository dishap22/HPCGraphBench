"""
Google Gemini API model implementation.

Uses the `google-genai` SDK (pip install google-genai) to call the
Gemini family of models via the Google AI Studio free tier.

Free tier access (no credit card required):
    - gemini-3.7-flash
    - gemini-3.1-pro  (rate-limited)

Required environment variable:
    GOOGLE_API_KEY   — obtain from https://aistudio.google.com/apikey

Config keys (models.yaml):
    type:        gemini_api
    model_path:  <gemini model id, e.g. gemini-3.7-flash>
    max_tokens:  maximum output tokens  (default: 2048)
    temperature: sampling temperature   (default: 0.2)
    top_p:       nucleus sampling       (default: 0.95)
"""

import logging
import os
import time
from typing import Any, Dict

from src.models.base import BaseModel, GenerationResult

logger = logging.getLogger("benchmark.models.gemini_api")


class GeminiAPIModel(BaseModel):
    """Google Gemini API model wrapper (google-genai SDK).

    Wraps the Gemini generate_content API to present the same
    BaseModel interface as the local HuggingFace models so the
    benchmark pipeline is completely agnostic to the backend.
    """

    def __init__(self, config: Dict[str, Any]) -> None:
        """Initialise the Gemini client.

        Args:
            config: Model configuration from models.yaml.
        """
        self._name: str = config["name"]
        self._model_id: str = config["model_path"]
        self._max_tokens: int = config.get("max_tokens", 2048)
        self._temperature: float = config.get("temperature", 0.2)
        self._top_p: float = config.get("top_p", 0.95)

        api_key = config.get("api_key") or os.environ.get("GOOGLE_API_KEY", "")
        if not api_key:
            raise EnvironmentError(
                "GOOGLE_API_KEY environment variable is not set. "
                "Get a free key at https://aistudio.google.com/apikey"
            )

        try:
            from google import genai
            from google.genai import types as genai_types
        except ImportError:
            raise ImportError(
                "google-genai is not installed. Run: pip install google-genai"
            )

        self._client = genai.Client(api_key=api_key)
        self._genai_types = genai_types

        logger.info(
            "Initialised Gemini API model '%s' (model_id=%s)",
            self._name, self._model_id,
        )

    def generate(self, prompt: str) -> GenerationResult:
        """Generate a response via the Gemini API.

        Args:
            prompt: Raw prompt text.

        Returns:
            GenerationResult with the model's response and timing info.
        """
        config = self._genai_types.GenerateContentConfig(
            temperature=self._temperature,
            top_p=self._top_p,
            max_output_tokens=self._max_tokens,
        )

        start_time = time.perf_counter()
        response = self._client.models.generate_content(
            model=self._model_id,
            contents=prompt,
            config=config,
        )
        generation_time = time.perf_counter() - start_time

        response_text = response.text or ""

        # Extract token counts if available.
        prompt_tokens = None
        output_tokens = None
        if hasattr(response, "usage_metadata") and response.usage_metadata:
            prompt_tokens = getattr(response.usage_metadata, "prompt_token_count", None)
            output_tokens = getattr(response.usage_metadata, "candidates_token_count", None)

        logger.info(
            "Gemini '%s' generated %s tokens in %.2fs",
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
        logger.info("Cleanup called for Gemini API model '%s' (no-op)", self._name)
