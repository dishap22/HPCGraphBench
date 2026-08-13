"""
Correctness evaluation — compares model output against reference output.

Each problem has a different comparison strategy:
    - BFS:                Exact integer match of dist[] arrays
    - SSSP:               Floating-point comparison with configurable tolerance
    - Triangle Counting:  Exact integer match of the triangle count
"""

import logging
import math
from dataclasses import dataclass
from pathlib import Path
from typing import List, Optional, Tuple

logger = logging.getLogger("benchmark.evaluator.comparator")


@dataclass
class EvalResult:
    """Result of a correctness evaluation.

    Attributes:
        correct: True if the output matches the reference.
        details: Human-readable description of the comparison result.
        num_values: Total number of values compared.
        num_mismatches: Number of mismatched values (0 if correct).
    """
    correct: bool
    details: str
    num_values: int = 0
    num_mismatches: int = 0


def compare_output(
    problem: str,
    actual_stdout: str,
    expected_file: Path,
    tolerance: float = 1e-6,
) -> EvalResult:
    """Compare actual program output against expected reference output.

    Args:
        problem: Problem name ('bfs', 'sssp', 'triangle_counting').
        actual_stdout: Standard output from the generated binary.
        expected_file: Path to the expected output file (from baseline).
        tolerance: Relative tolerance for floating-point comparison (SSSP).

    Returns:
        EvalResult indicating correctness and details.
    """
    expected_file = Path(expected_file)

    if not expected_file.exists():
        return EvalResult(
            correct=False,
            details=f"Expected output file not found: {expected_file}",
        )

    try:
        raw_bytes = expected_file.read_bytes()
        if raw_bytes.startswith(b"\xff\xfe") or raw_bytes.startswith(b"\xfe\xff"):
            expected_text = raw_bytes.decode("utf-16", errors="replace").strip()
        else:
            try:
                expected_text = raw_bytes.decode("utf-8").strip()
            except UnicodeDecodeError:
                expected_text = raw_bytes.decode("latin1", errors="replace").strip()
    except Exception as e:
        return EvalResult(
            correct=False,
            details=f"Failed to read expected file {expected_file}: {e}",
        )
    actual_text = actual_stdout.strip()

    if not actual_text:
        return EvalResult(
            correct=False,
            details="No output produced by generated binary",
        )

    if problem == "bfs":
        return _compare_bfs(actual_text, expected_text)
    elif problem == "sssp":
        return _compare_sssp(actual_text, expected_text, tolerance)
    elif problem == "triangle_counting":
        return _compare_triangle_counting(actual_text, expected_text)
    else:
        return EvalResult(
            correct=False,
            details=f"Unknown problem type: {problem}",
        )


def _compare_bfs(actual: str, expected: str) -> EvalResult:
    """Compare BFS distance arrays — exact integer match.

    Both arrays are expected as space-separated integers on a single line.

    Args:
        actual: Actual output (space-separated dist values).
        expected: Expected output (space-separated dist values).

    Returns:
        EvalResult.
    """
    try:
        actual_vals = list(map(int, actual.split()))
        expected_vals = list(map(int, expected.split()))
    except ValueError as e:
        return EvalResult(
            correct=False,
            details=f"Parse error in BFS output: {e}",
        )

    if len(actual_vals) != len(expected_vals):
        return EvalResult(
            correct=False,
            details=(
                f"Length mismatch: actual={len(actual_vals)}, "
                f"expected={len(expected_vals)}"
            ),
            num_values=len(expected_vals),
            num_mismatches=abs(len(actual_vals) - len(expected_vals)),
        )

    mismatches = []
    for i, (a, e) in enumerate(zip(actual_vals, expected_vals)):
        if a != e:
            mismatches.append(i)

    n = len(expected_vals)
    if mismatches:
        first_few = mismatches[:5]
        details_parts = [f"vertex {i}: actual={actual_vals[i]}, expected={expected_vals[i]}" for i in first_few]
        details = (
            f"{len(mismatches)} of {n} distances differ. "
            f"First mismatches: {'; '.join(details_parts)}"
        )
        return EvalResult(
            correct=False,
            details=details,
            num_values=n,
            num_mismatches=len(mismatches),
        )

    return EvalResult(
        correct=True,
        details=f"All {n} distances match",
        num_values=n,
        num_mismatches=0,
    )


def _compare_sssp(actual: str, expected: str, tolerance: float) -> EvalResult:
    """Compare SSSP distance arrays — floating-point with tolerance.

    Values are space-separated; 'inf' tokens represent unreachable vertices.

    Args:
        actual: Actual output.
        expected: Expected output.
        tolerance: Relative tolerance for float comparison.

    Returns:
        EvalResult.
    """
    def parse_sssp_values(text: str) -> List[float]:
        vals = []
        for token in text.split():
            if token.lower() == "inf" or token.lower() == "infinity":
                vals.append(float("inf"))
            else:
                vals.append(float(token))
        return vals

    try:
        actual_vals = parse_sssp_values(actual)
        expected_vals = parse_sssp_values(expected)
    except ValueError as e:
        return EvalResult(
            correct=False,
            details=f"Parse error in SSSP output: {e}",
        )

    if len(actual_vals) != len(expected_vals):
        return EvalResult(
            correct=False,
            details=(
                f"Length mismatch: actual={len(actual_vals)}, "
                f"expected={len(expected_vals)}"
            ),
            num_values=len(expected_vals),
            num_mismatches=abs(len(actual_vals) - len(expected_vals)),
        )

    mismatches = []
    for i, (a, e) in enumerate(zip(actual_vals, expected_vals)):
        if not _floats_match(a, e, tolerance):
            mismatches.append(i)

    n = len(expected_vals)
    if mismatches:
        first_few = mismatches[:5]
        details_parts = [
            f"vertex {i}: actual={actual_vals[i]:.6f}, expected={expected_vals[i]:.6f}"
            for i in first_few
        ]
        details = (
            f"{len(mismatches)} of {n} distances differ. "
            f"First mismatches: {'; '.join(details_parts)}"
        )
        return EvalResult(
            correct=False,
            details=details,
            num_values=n,
            num_mismatches=len(mismatches),
        )

    return EvalResult(
        correct=True,
        details=f"All {n} distances match (tolerance={tolerance})",
        num_values=n,
        num_mismatches=0,
    )


def _compare_triangle_counting(actual: str, expected: str) -> EvalResult:
    """Compare triangle counts — exact integer match.

    Args:
        actual: Actual output (single integer).
        expected: Expected output (single integer).

    Returns:
        EvalResult.
    """
    try:
        actual_count = int(actual.strip())
        expected_count = int(expected.strip())
    except ValueError as e:
        return EvalResult(
            correct=False,
            details=f"Parse error in triangle count: {e}",
        )

    if actual_count == expected_count:
        return EvalResult(
            correct=True,
            details=f"Triangle count matches: {expected_count}",
            num_values=1,
            num_mismatches=0,
        )
    else:
        return EvalResult(
            correct=False,
            details=(
                f"Triangle count mismatch: actual={actual_count}, "
                f"expected={expected_count}"
            ),
            num_values=1,
            num_mismatches=1,
        )


def _floats_match(a: float, b: float, tolerance: float) -> bool:
    """Check if two floats match within relative tolerance.

    Handles inf and nan values:
    - inf == inf is True
    - nan != nan (always mismatch)

    Args:
        a: First value.
        b: Second value.
        tolerance: Relative tolerance.

    Returns:
        True if the values are considered equal.
    """
    if math.isinf(a) and math.isinf(b):
        return (a > 0) == (b > 0)  # Same sign of infinity.
    if math.isnan(a) or math.isnan(b):
        return False
    if b == 0.0:
        return abs(a) < tolerance
    return abs(a - b) / max(abs(b), 1e-12) < tolerance
