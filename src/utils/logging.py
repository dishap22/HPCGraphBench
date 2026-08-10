"""
Structured logging setup for the benchmark framework.

Provides a consistent logging configuration with both file and console
handlers.  All benchmark scripts should call setup_logging() once at
startup.
"""

import logging
import sys
from pathlib import Path
from typing import Optional


_CONFIGURED = False


def setup_logging(
    log_file: Optional[Path] = None,
    level: int = logging.INFO,
    name: Optional[str] = None,
) -> logging.Logger:
    """Configure and return a logger with console and optional file output.

    This function is idempotent — calling it multiple times with the same
    arguments returns the same logger without adding duplicate handlers.

    Args:
        log_file: Optional path to a log file.  Parent directories are
            created automatically.
        level: Logging level (default: INFO).
        name: Logger name.  If None, configures the root logger.

    Returns:
        The configured logger instance.
    """
    global _CONFIGURED

    logger = logging.getLogger(name)
    logger.setLevel(level)

    # Avoid adding duplicate handlers on repeated calls.
    if _CONFIGURED and logger.handlers:
        return logger

    formatter = logging.Formatter(
        fmt="%(asctime)s | %(levelname)-8s | %(name)s | %(message)s",
        datefmt="%Y-%m-%d %H:%M:%S",
    )

    # Console handler — always present.
    console_handler = logging.StreamHandler(sys.stdout)
    console_handler.setLevel(level)
    console_handler.setFormatter(formatter)
    logger.addHandler(console_handler)

    # File handler — only if a path is provided.
    if log_file is not None:
        log_file = Path(log_file)
        log_file.parent.mkdir(parents=True, exist_ok=True)
        file_handler = logging.FileHandler(log_file, encoding="utf-8")
        file_handler.setLevel(level)
        file_handler.setFormatter(formatter)
        logger.addHandler(file_handler)

    _CONFIGURED = True
    return logger


def get_logger(name: str) -> logging.Logger:
    """Get a child logger by name.

    This should be called after setup_logging() has been invoked at least
    once.  The returned logger inherits the root logger's handlers.

    Args:
        name: Dot-separated logger name (e.g., 'benchmark.compiler').

    Returns:
        A logger instance.
    """
    return logging.getLogger(name)
