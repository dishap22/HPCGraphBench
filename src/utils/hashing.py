"""
Deterministic hashing for run identification and deduplication.

Used to detect whether a particular (model, problem, level, run)
combination has already been executed, enabling resumable benchmarks.
"""

import hashlib
import json
from typing import Any, Dict


def hash_run_config(
    model: str,
    problem: str,
    level: str,
    run: int,
) -> str:
    """Compute a deterministic hash for a specific benchmark run.

    The hash is based on a canonical JSON serialization of the run
    parameters, ensuring consistent ordering and formatting.

    Args:
        model: Model name (e.g., 'hpc-coder-v2-1.3b').
        problem: Problem name (e.g., 'bfs').
        level: Prompt level (e.g., 'l1').
        run: Run number (1-indexed).

    Returns:
        Hex digest string (SHA-256, first 16 characters).
    """
    config: Dict[str, Any] = {
        "model": model,
        "problem": problem,
        "level": level,
        "run": run,
    }
    canonical = json.dumps(config, sort_keys=True, separators=(",", ":"))
    return hashlib.sha256(canonical.encode("utf-8")).hexdigest()[:16]


def hash_prompt(prompt: str) -> str:
    """Compute a hash of a prompt for change detection.

    Args:
        prompt: The prompt text.

    Returns:
        Hex digest string (SHA-256, first 16 characters).
    """
    return hashlib.sha256(prompt.encode("utf-8")).hexdigest()[:16]
