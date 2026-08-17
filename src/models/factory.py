"""
Model factory — creates model instances from configuration dictionaries.

Adding a new model type requires:
    1. Creating a new module in src/models/ with a class inheriting BaseModel.
    2. Adding the type string to the _MODEL_REGISTRY below.
"""

import logging
from typing import Any, Dict

from src.models.base import BaseModel

logger = logging.getLogger("benchmark.models.factory")

# Registry mapping type strings to model classes.
# Classes are imported lazily to avoid importing heavy dependencies
# (torch, transformers) when they are not needed.
_MODEL_REGISTRY: Dict[str, str] = {
    # Local HuggingFace inference (GPU required).
    "hf_local":    "src.models.hf_local.HFLocalModel",
    # Google Gemini API (free tier via Google AI Studio).
    "gemini_api":  "src.models.gemini_api.GeminiAPIModel",
    # Any OpenAI-compatible API: Groq (free), DeepSeek, OpenRouter, etc.
    "openai_api":  "src.models.openai_api.OpenAIAPIModel",
}


def create_model(config: Dict[str, Any]) -> BaseModel:
    """Create a model instance from a configuration dictionary.

    Args:
        config: Model configuration from models.yaml.  Must contain
            a 'type' key that maps to a registered model class.

    Returns:
        An initialized BaseModel instance.

    Raises:
        ValueError: If the model type is not registered.
        ImportError: If the required model module cannot be imported.
    """
    model_type = config.get("type")
    if model_type is None:
        raise ValueError(f"Model config missing 'type' field: {config.get('name')}")

    class_path = _MODEL_REGISTRY.get(model_type)
    if class_path is None:
        registered = ", ".join(sorted(_MODEL_REGISTRY.keys()))
        raise ValueError(
            f"Unknown model type '{model_type}' for model '{config.get('name')}'. "
            f"Registered types: [{registered}]"
        )

    # Lazy import: resolve the class path.
    module_path, class_name = class_path.rsplit(".", 1)
    import importlib
    module = importlib.import_module(module_path)
    model_class = getattr(module, class_name)

    logger.info(
        "Creating model '%s' (type=%s, class=%s)",
        config.get("name"), model_type, class_name,
    )

    return model_class(config)
