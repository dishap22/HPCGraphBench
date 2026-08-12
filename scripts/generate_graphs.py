#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Deterministic test graph generator.

Generates random graphs in the correct input format for each problem:
    - BFS:                CSR format (undirected, connected)
    - SSSP:               Edge list format (directed, weighted)
    - Triangle Counting:  CSR format (undirected, sorted neighbor lists)

All graphs are seeded for reproducibility.

Usage:
    python scripts/generate_graphs.py [--config configs/benchmark.yaml]
"""

import argparse
import sys
from pathlib import Path
from typing import Dict, List, Set, Tuple

import numpy as np

# Add project root to path.
PROJECT_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(PROJECT_ROOT))

from src.utils.io import load_yaml, ensure_dir


def generate_random_undirected_graph(
    n: int,
    avg_degree: int,
    rng: np.random.RandomState,
) -> List[Tuple[int, int]]:
    """Generate a random undirected connected graph.

    Uses Erdos-Renyi style random edges, then adds a spanning tree
    to guarantee connectivity.

    Args:
        n: Number of vertices.
        avg_degree: Average degree (edges = n * avg_degree / 2).
        rng: Seeded random state.

    Returns:
        List of (u, v) edge tuples (undirected, u < v).
    """
    target_edges = n * avg_degree // 2
    edge_set: Set[Tuple[int, int]] = set()

    # Step 1: Random spanning tree for connectivity.
    perm = rng.permutation(n)
    for i in range(1, n):
        u = int(perm[i])
        v = int(perm[rng.randint(0, i)])
        edge = (min(u, v), max(u, v))
        edge_set.add(edge)

    # Step 2: Fill remaining edges randomly.
    attempts = 0
    max_attempts = target_edges * 10
    while len(edge_set) < target_edges and attempts < max_attempts:
        u = int(rng.randint(0, n))
        v = int(rng.randint(0, n))
        if u != v:
            edge = (min(u, v), max(u, v))
            edge_set.add(edge)
        attempts += 1

    return sorted(edge_set)


def edges_to_csr(
    n: int,
    edges: List[Tuple[int, int]],
    directed: bool = False,
) -> Tuple[List[int], List[int]]:
    """Convert edge list to CSR format.

    Args:
        n: Number of vertices.
        edges: List of (u, v) edge tuples.
        directed: If False, adds both (u,v) and (v,u) directions.

    Returns:
        (row_offsets, col_indices) tuple.
    """
    # Build adjacency lists.
    adj: Dict[int, List[int]] = {i: [] for i in range(n)}
    for u, v in edges:
        adj[u].append(v)
        if not directed:
            adj[v].append(u)

    # Sort neighbor lists (required for triangle counting).
    for v in range(n):
        adj[v].sort()

    # Build CSR arrays.
    row_offsets = [0]
    col_indices = []
    for v in range(n):
        col_indices.extend(adj[v])
        row_offsets.append(len(col_indices))

    return row_offsets, col_indices


def write_bfs_graph(
    path: Path,
    n: int,
    row_offsets: List[int],
    col_indices: List[int],
    source: int,
) -> None:
    """Write a BFS graph in CSR format.

    Format:
        n m source
        row_offsets[0] row_offsets[1] ... row_offsets[n]
        col_indices[0] col_indices[1] ... col_indices[m-1]
    """
    m = len(col_indices)
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"{n} {m} {source}\n")
        f.write(" ".join(map(str, row_offsets)) + "\n")
        f.write(" ".join(map(str, col_indices)) + "\n")


def write_sssp_graph(
    path: Path,
    n: int,
    edges: List[Tuple[int, int, float]],
    source: int,
) -> None:
    """Write an SSSP graph in edge list format.

    Format:
        n m source
        src[0] dst[0] weight[0]
        ...
    """
    m = len(edges)
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"{n} {m} {source}\n")
        for u, v, w in edges:
            f.write(f"{u} {v} {w:.6f}\n")


def write_tc_graph(
    path: Path,
    n: int,
    row_offsets: List[int],
    col_indices: List[int],
) -> None:
    """Write a Triangle Counting graph in CSR format.

    Format:
        n m
        row_offsets[0] row_offsets[1] ... row_offsets[n]
        col_indices[0] col_indices[1] ... col_indices[m-1]
    """
    m = len(col_indices)
    with open(path, "w", encoding="utf-8") as f:
        f.write(f"{n} {m}\n")
        f.write(" ".join(map(str, row_offsets)) + "\n")
        f.write(" ".join(map(str, col_indices)) + "\n")


def generate_all_graphs(config: dict) -> None:
    """Generate all test graphs based on benchmark configuration.

    Args:
        config: Parsed benchmark.yaml configuration.
    """
    graph_config = config.get("graph_generation", {})
    sizes = graph_config.get("sizes", [1000, 10000, 100000])
    edge_density = graph_config.get("edge_density", 10)
    seed = graph_config.get("seed", 42)
    weight_range = graph_config.get("weight_range", [1.0, 100.0])
    datasets_dir = Path(config.get("datasets_dir", "datasets"))

    print(f"Generating graphs: sizes={sizes}, density={edge_density}, seed={seed}")

    for size in sizes:
        rng = np.random.RandomState(seed + size)
        source = int(rng.randint(0, size))

        # ------------------------------------------------------------------
        # BFS graph (undirected, CSR)
        # ------------------------------------------------------------------
        bfs_dir = ensure_dir(datasets_dir / "bfs")
        edges = generate_random_undirected_graph(size, edge_density, rng)
        row_offsets, col_indices = edges_to_csr(size, edges, directed=False)
        graph_path = bfs_dir / f"graph_{size}.txt"
        write_bfs_graph(graph_path, size, row_offsets, col_indices, source)
        print(f"  BFS graph:  n={size}, m={len(col_indices)}, source={source} -> {graph_path}")

        # ------------------------------------------------------------------
        # SSSP graph (directed, weighted, edge list)
        # ------------------------------------------------------------------
        sssp_dir = ensure_dir(datasets_dir / "sssp")
        # Generate directed edges with random weights.
        sssp_edges = []
        for u, v in edges:
            w = rng.uniform(weight_range[0], weight_range[1])
            sssp_edges.append((u, v, w))
            # Add reverse edge with different weight for directed graph.
            w2 = rng.uniform(weight_range[0], weight_range[1])
            sssp_edges.append((v, u, w2))
        graph_path = sssp_dir / f"graph_{size}.txt"
        write_sssp_graph(graph_path, size, sssp_edges, source)
        print(f"  SSSP graph: n={size}, m={len(sssp_edges)}, source={source} -> {graph_path}")

        # ------------------------------------------------------------------
        # Triangle Counting graph (undirected, CSR, sorted)
        # ------------------------------------------------------------------
        tc_dir = ensure_dir(datasets_dir / "triangle_counting")
        # Reuse the undirected edges — CSR is already sorted.
        tc_edges = generate_random_undirected_graph(size, edge_density, rng)
        tc_row_offsets, tc_col_indices = edges_to_csr(size, tc_edges, directed=False)
        graph_path = tc_dir / f"graph_{size}.txt"
        write_tc_graph(graph_path, size, tc_row_offsets, tc_col_indices)
        print(f"  TC graph:   n={size}, m={len(tc_col_indices)} -> {graph_path}")

    print("\nGraph generation complete.")


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate test graphs for the benchmark.")
    parser.add_argument(
        "--config",
        type=str,
        default="configs/benchmark.yaml",
        help="Path to benchmark config file.",
    )
    args = parser.parse_args()

    config = load_yaml(Path(args.config))
    generate_all_graphs(config)


if __name__ == "__main__":
    main()
