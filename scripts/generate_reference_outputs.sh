#!/bin/bash
# ============================================================================
# Generate reference outputs from baseline solutions.
#
# Compiles each baseline function + driver harness, runs on all generated
# graphs, and stores expected outputs for correctness evaluation.
#
# Usage:
#   bash scripts/generate_reference_outputs.sh [--config configs/benchmark.yaml]
#
# Prerequisites:
#   - g++ with OpenMP support
#   - Test graphs already generated (run generate_graphs.py first)
# ============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

COMPILER="g++"
FLAGS="-O3 -fopenmp -std=c++17"

REFERENCES_DIR="$PROJECT_ROOT/references"
DRIVERS_DIR="$PROJECT_ROOT/drivers"
DATASETS_DIR="$PROJECT_ROOT/datasets"
BUILD_DIR="$PROJECT_ROOT/.build_reference"

mkdir -p "$BUILD_DIR"

echo "=== Generating reference outputs ==="
echo "Project root: $PROJECT_ROOT"
echo ""

# ---- BFS ----
echo "--- BFS ---"
cat "$REFERENCES_DIR/bfs/baseline.cpp" "$DRIVERS_DIR/bfs_driver.cpp" > "$BUILD_DIR/bfs_full.cpp"
$COMPILER $FLAGS -o "$BUILD_DIR/bfs_ref" "$BUILD_DIR/bfs_full.cpp"
echo "  Compiled BFS reference binary."

for graph_file in "$DATASETS_DIR/bfs"/graph_*.txt; do
    if [ ! -f "$graph_file" ]; then
        echo "  No BFS graphs found in $DATASETS_DIR/bfs/"
        break
    fi
    size=$(basename "$graph_file" .txt | sed 's/graph_//')
    expected_file="$DATASETS_DIR/bfs/expected_${size}.txt"
    "$BUILD_DIR/bfs_ref" < "$graph_file" > "$expected_file"
    echo "  Generated: $expected_file"
done

# ---- SSSP ----
echo "--- SSSP ---"
cat "$REFERENCES_DIR/sssp/baseline.cpp" "$DRIVERS_DIR/sssp_driver.cpp" > "$BUILD_DIR/sssp_full.cpp"
$COMPILER $FLAGS -o "$BUILD_DIR/sssp_ref" "$BUILD_DIR/sssp_full.cpp"
echo "  Compiled SSSP reference binary."

for graph_file in "$DATASETS_DIR/sssp"/graph_*.txt; do
    if [ ! -f "$graph_file" ]; then
        echo "  No SSSP graphs found in $DATASETS_DIR/sssp/"
        break
    fi
    size=$(basename "$graph_file" .txt | sed 's/graph_//')
    expected_file="$DATASETS_DIR/sssp/expected_${size}.txt"
    "$BUILD_DIR/sssp_ref" < "$graph_file" > "$expected_file"
    echo "  Generated: $expected_file"
done

# ---- Triangle Counting ----
echo "--- Triangle Counting ---"
cat "$REFERENCES_DIR/triangle_counting/baseline.cpp" "$DRIVERS_DIR/triangle_counting_driver.cpp" > "$BUILD_DIR/tc_full.cpp"
$COMPILER $FLAGS -o "$BUILD_DIR/tc_ref" "$BUILD_DIR/tc_full.cpp"
echo "  Compiled Triangle Counting reference binary."

for graph_file in "$DATASETS_DIR/triangle_counting"/graph_*.txt; do
    if [ ! -f "$graph_file" ]; then
        echo "  No TC graphs found in $DATASETS_DIR/triangle_counting/"
        break
    fi
    size=$(basename "$graph_file" .txt | sed 's/graph_//')
    expected_file="$DATASETS_DIR/triangle_counting/expected_${size}.txt"
    "$BUILD_DIR/tc_ref" < "$graph_file" > "$expected_file"
    echo "  Generated: $expected_file"
done

echo ""
echo "=== Reference output generation complete ==="
echo "Clean up build artifacts with: rm -rf $BUILD_DIR"
