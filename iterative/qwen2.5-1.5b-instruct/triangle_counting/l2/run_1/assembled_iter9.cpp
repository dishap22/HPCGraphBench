#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to count the number of triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    vector<vector<int>> adj(n); // Adjacency list representation

    // Build the adjacency list
    for (int i = 0; i < n; ++i) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            adj[col_indices[j]].push_back(i);
        }
    }

    long long total_triangles = 0;

    // Parallel loop over each vertex
    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        sort(adj[i].begin(), adj[i].end()); // Sort the neighbors of vertex i

        for (auto& neighbor : adj[i]) {
            if (neighbor > i) { // Skip self-loops
                auto it_v = lower_bound(col_indices + row_offsets[neighbor], col_indices + row_offsets[neighbor + 1], i);

                while (it_v != col_indices + row_offsets[neighbor + 1] && *it_v == i) {
                    ++it_v;
                }

                if (it_v != col_indices + row_offsets[neighbor + 1]) {
                    auto it_w = lower_bound(col_indices + row_offsets[*it_v], col_indices + row_offsets[*it_v + 1], neighbor);

                    while (it_w != col_indices + row_offsets[*it_v + 1] && *it_w == neighbor) {
                        ++it_w;
                    }

                    if (it_w != col_indices + row_offsets[*it_v + 1]) {
                        total_triangles += min(it_v - col_indices, it_w - col_indices);
                    }
                }
            }
        }
    }

    return total_triangles;
}

// ======================================================================
// DRIVER HARNESS (auto-generated — do not edit)
// ======================================================================

// ============================================================================
// Triangle Counting Driver Harness
// ============================================================================
// This file is appended to the generated count_triangles() function to
// create a compilable program.  It reads a CSR graph from stdin, calls
// count_triangles(), and prints the triangle count to stdout.
//
// Input format (stdin):
//   n m
//   row_offsets[0] row_offsets[1] ... row_offsets[n]
//   col_indices[0] col_indices[1] ... col_indices[m-1]
//
// Output format (stdout):
//   <count>
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <vector>


int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "ERROR: failed to read n, m\n");
        return 1;
    }

    std::vector<int> row_offsets(n + 1);
    for (int i = 0; i <= n; i++) {
        if (scanf("%d", &row_offsets[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read row_offsets[%d]\n", i);
            return 1;
        }
    }

    std::vector<int> col_indices(m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &col_indices[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read col_indices[%d]\n", i);
            return 1;
        }
    }

    long long count = count_triangles(n, row_offsets.data(), col_indices.data());
    printf("%lld\n", count);

    return 0;
}
