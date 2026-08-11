"""
Robust C++ function extraction from LLM outputs.

Models return a mix of markdown-fenced code blocks, explanatory text, and
sometimes multiple code snippets.  This module implements heuristics to
reliably extract the intended C++ function from that output.
"""

import re
from typing import List, Optional


# Function signatures we expect (used for heuristic selection).
_KNOWN_SIGNATURES = [
    "void bfs(",
    "void sssp(",
    "long long count_triangles(",
]


def extract_cpp_function(response: str) -> Optional[str]:
    """Extract C++ function code from a model's raw response text.

    Extraction strategy (in priority order):
        1. Look for markdown fenced code blocks (```cpp, ```c++, ```)
        2. If multiple blocks found, pick the one containing a known
           function signature, or the longest block.
        3. If no fenced blocks, treat the entire response as code if it
           looks like C++ (contains #include or a known signature).
        4. Strip any main() function if the model included one despite
           instructions not to.

    Args:
        response: Raw text output from the language model.

    Returns:
        Extracted C++ code as a string, or None if extraction failed.
    """
    if not response or not response.strip():
        return None

    # Step 1: Extract fenced code blocks.
    blocks = _extract_fenced_blocks(response)

    if blocks:
        # Step 2: Pick the best block.
        code = _select_best_block(blocks)
    else:
        # Step 3: Fallback — treat response as raw code.
        code = _try_raw_extraction(response)

    if code is None:
        return None

    # Step 4: Clean up the code.
    code = _strip_main_function(code)
    code = _clean_code(code)

    return code if code.strip() else None


def _extract_fenced_blocks(text: str) -> List[str]:
    """Extract all fenced code blocks from markdown text.

    Supports: ```cpp, ```c++, ```c, ```C++, ``` (generic)

    Args:
        text: Markdown text potentially containing fenced code blocks.

    Returns:
        List of code block contents (without the fence markers).
    """
    # Match fenced blocks: ```[language]\n...\n```
    pattern = r"```(?:cpp|c\+\+|c|C\+\+)?\s*\n(.*?)```"
    matches = re.findall(pattern, text, re.DOTALL)
    return [m.strip() for m in matches if m.strip()]


def _select_best_block(blocks: List[str]) -> Optional[str]:
    """Select the most likely C++ function block from multiple candidates.

    Priority:
        1. Block containing a known function signature.
        2. Longest block (likely the most complete implementation).

    Args:
        blocks: List of extracted code blocks.

    Returns:
        The best candidate block, or None.
    """
    if len(blocks) == 1:
        return blocks[0]

    # Prefer blocks with known function signatures.
    for block in blocks:
        for sig in _KNOWN_SIGNATURES:
            if sig in block:
                return block

    # Fallback: pick the longest block.
    return max(blocks, key=len)


def _try_raw_extraction(text: str) -> Optional[str]:
    """Attempt to extract C++ code from non-fenced response text.

    Checks if the text looks like C++ source code (contains #include
    directives or known function signatures) and extracts from the
    start of the C++ code block.

    Args:
        text: Raw response text.

    Returns:
        The text as code if it looks like C++, or None.
    """
    indicators = ["#include", "void bfs(", "void sssp(", "long long count_triangles("]
    text_stripped = text.strip()

    earliest_idx = -1
    for indicator in indicators:
        idx = text_stripped.find(indicator)
        if idx != -1:
            if earliest_idx == -1 or idx < earliest_idx:
                earliest_idx = idx

    if earliest_idx != -1:
        return text_stripped[earliest_idx:]

    # Fallback search for C++ function declaration
    match = re.search(r"\b(void|long long|int)\s+[a-zA-Z_]\w*\s*\(", text_stripped)
    if match:
        return text_stripped[match.start():]

    return None


def _strip_main_function(code: str) -> str:
    """Remove any main() function from the code.

    Some models include a main() despite explicit instructions not to.
    We strip it since we provide our own driver harness.

    Args:
        code: C++ source code.

    Returns:
        Code with main() function removed.
    """
    # Match 'int main(...)' followed by a balanced brace block.
    # This regex handles nested braces up to a reasonable depth.
    pattern = r"\n?\s*int\s+main\s*\([^)]*\)\s*\{" 
    match = re.search(pattern, code)
    if match is None:
        return code

    # Find the matching closing brace by counting braces.
    start = match.start()
    brace_start = code.index("{", match.start())
    depth = 0
    end = brace_start
    for i in range(brace_start, len(code)):
        if code[i] == "{":
            depth += 1
        elif code[i] == "}":
            depth -= 1
            if depth == 0:
                end = i + 1
                break

    return code[:start] + code[end:]


def _clean_code(code: str) -> str:
    """Clean up extracted code: remove leading/trailing whitespace,
    normalize line endings.

    Args:
        code: Raw extracted C++ code.

    Returns:
        Cleaned code string.
    """
    # Normalize line endings.
    code = code.replace("\r\n", "\n")

    # Remove trailing whitespace on each line.
    lines = [line.rstrip() for line in code.split("\n")]

    # Remove leading/trailing blank lines.
    while lines and not lines[0].strip():
        lines.pop(0)
    while lines and not lines[-1].strip():
        lines.pop()

    return "\n".join(lines)
