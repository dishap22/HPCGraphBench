"""
File I/O utilities for the benchmark framework.

Provides helpers for loading configs, prompts, saving artifacts,
and ensuring directory structures exist.
"""

from pathlib import Path
from typing import Any, Dict, Optional

import yaml


def load_yaml(path: Path) -> Dict[str, Any]:
    """Load and parse a YAML configuration file.

    Args:
        path: Absolute or relative path to the YAML file.

    Returns:
        Parsed YAML content as a dictionary.

    Raises:
        FileNotFoundError: If the YAML file does not exist.
        yaml.YAMLError: If the file contains invalid YAML.
    """
    path = Path(path)
    if not path.exists():
        raise FileNotFoundError(f"Config file not found: {path}")
    with open(path, "r", encoding="utf-8") as f:
        return yaml.safe_load(f)


def load_prompt(prompts_dir: Path, problem: str, level: str) -> str:
    """Load a prompt text file for a given problem and prompt level.

    Args:
        prompts_dir: Root directory containing prompt subdirectories.
        problem: Problem name (e.g., 'bfs', 'sssp', 'triangle_counting').
        level: Prompt level (e.g., 'l1', 'l2', 'l3').

    Returns:
        The prompt text content.

    Raises:
        FileNotFoundError: If the prompt file does not exist.
    """
    prompt_path = Path(prompts_dir) / problem / f"{level}.txt"
    if not prompt_path.exists():
        raise FileNotFoundError(
            f"Prompt not found: {prompt_path}\n"
            f"Expected at: {prompts_dir}/{problem}/{level}.txt"
        )
    return prompt_path.read_text(encoding="utf-8").strip()


def load_driver(drivers_dir: Path, problem: str) -> str:
    """Load the driver harness C++ code for a given problem.

    Args:
        drivers_dir: Directory containing driver harness files.
        problem: Problem name.

    Returns:
        The driver C++ source code.

    Raises:
        FileNotFoundError: If the driver file does not exist.
    """
    driver_path = Path(drivers_dir) / f"{problem}_driver.cpp"
    if not driver_path.exists():
        raise FileNotFoundError(f"Driver not found: {driver_path}")
    return driver_path.read_text(encoding="utf-8")


def save_artifact(path: Path, content: str) -> None:
    """Save content to a file, creating parent directories as needed.

    Args:
        path: Target file path.
        content: Text content to write.
    """
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content, encoding="utf-8")


def ensure_dir(path: Path) -> Path:
    """Create a directory (and parents) if it does not exist.

    Args:
        path: Directory path to create.

    Returns:
        The created/existing directory path.
    """
    path = Path(path)
    path.mkdir(parents=True, exist_ok=True)
    return path


def load_json(path: Path) -> Dict[str, Any]:
    """Load and parse a JSON file.

    Args:
        path: Path to the JSON file.

    Returns:
        Parsed JSON content.
    """
    import json
    path = Path(path)
    if not path.exists():
        raise FileNotFoundError(f"JSON file not found: {path}")
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def save_json(path: Path, data: Dict[str, Any]) -> None:
    """Save data as JSON, creating parent directories as needed.

    Args:
        path: Target file path.
        data: Dictionary to serialize as JSON.
    """
    import json
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=2, default=str)
