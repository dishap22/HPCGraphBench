"""
Source code assembler — combines a generated function with its driver harness.

The LLM generates only the function (e.g. void bfs(...)).  This module
prepends the function code to the problem-specific driver harness that
provides main(), I/O, and graph loading.  The result is a single
compilable .cpp file.

Important: The driver harness #includes its own headers and forward-declares
the generated function, so the function code is placed BEFORE the driver.
Any #include directives in the generated function are preserved and will
be seen by the compiler before the driver's includes (duplicate includes
are harmless in C++).
"""

import logging
from pathlib import Path
from typing import Optional

from src.utils.io import load_driver

logger = logging.getLogger("benchmark.compiler.assembler")

# Separator comment placed between the generated function and the driver.
_SEPARATOR = (
    "\n\n"
    "// " + "=" * 70 + "\n"
    "// DRIVER HARNESS (auto-generated — do not edit)\n"
    "// " + "=" * 70 + "\n"
    "\n"
)


def assemble_source(
    function_code: str,
    problem: str,
    drivers_dir: Path,
) -> str:
    """Combine generated function code with its driver harness.

    The driver harness files are expected at:
        <drivers_dir>/<problem>_driver.cpp

    The driver contains a forward declaration of the function, a main()
    that reads input, calls the function, and prints output.  The
    generated function is placed ABOVE the driver so that any #include
    directives it contains are processed first.

    Args:
        function_code: The extracted C++ function from the LLM.
        problem: Problem name ('bfs', 'sssp', 'triangle_counting').
        drivers_dir: Path to the drivers directory.

    Returns:
        Complete, compilable C++ source code as a string.

    Raises:
        FileNotFoundError: If the driver harness for the problem is missing.
    """
    driver_code = load_driver(drivers_dir, problem)

    # Remove the forward declaration from the driver since we have the
    # actual implementation.  The driver's forward declaration is identified
    # by a comment line containing "Forward declaration".
    driver_lines = driver_code.split("\n")
    filtered_lines = []
    skip_next_blank = False
    for line in driver_lines:
        if "Forward declaration" in line:
            skip_next_blank = True
            continue
        # Skip the actual forward-declaration line (the one after the comment).
        if skip_next_blank:
            stripped = line.strip()
            if stripped.startswith("void ") or stripped.startswith("long long "):
                skip_next_blank = False
                continue
            if stripped == "":
                continue
            skip_next_blank = False
        filtered_lines.append(line)

    cleaned_driver = "\n".join(filtered_lines)

    assembled = function_code + _SEPARATOR + cleaned_driver

    logger.info("Assembled source for problem '%s' (%d lines)", problem, assembled.count("\n") + 1)

    return assembled
