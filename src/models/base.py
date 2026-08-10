"""
Abstract base class for language models.

All model implementations must inherit from BaseModel and implement
the generate() method.  This ensures the benchmark runner is agnostic
to the underlying inference framework.
"""

from abc import ABC, abstractmethod
from dataclasses import dataclass
from typing import Optional


@dataclass
class GenerationResult:
    """Container for a single generation output.

    Attributes:
        response: The raw text output from the model.
        generation_time: Wall-clock time for generation in seconds.
        prompt_tokens: Number of tokens in the formatted prompt (if available).
        output_tokens: Number of tokens generated (if available).
    """
    response: str
    generation_time: float
    prompt_tokens: Optional[int] = None
    output_tokens: Optional[int] = None


class BaseModel(ABC):
    """Abstract base for all language model wrappers.

    Subclasses must implement:
        - generate(prompt) -> GenerationResult
        - get_name() -> str
        - cleanup() -> None
    """

    @abstractmethod
    def generate(self, prompt: str) -> GenerationResult:
        """Generate a response for the given prompt.

        Args:
            prompt: The raw prompt text (before model-specific formatting).
                Model implementations handle their own prompt formatting
                (chat template, instruct template, raw completion).

        Returns:
            A GenerationResult containing the model's response and timing.
        """
        ...

    @abstractmethod
    def get_name(self) -> str:
        """Return the human-readable model name.

        Returns:
            The model's display name (e.g., 'hpc-coder-v2-1.3b').
        """
        ...

    @abstractmethod
    def cleanup(self) -> None:
        """Release model resources (GPU memory, etc.).

        Called when the benchmark is done with this model.
        """
        ...

    def __repr__(self) -> str:
        return f"{self.__class__.__name__}(name={self.get_name()!r})"
