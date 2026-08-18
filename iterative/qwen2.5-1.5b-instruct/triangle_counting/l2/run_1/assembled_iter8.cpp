#include <omp.h>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long total_triangles = 0;
    std::vector<std::set<int>> adj(n);

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        if (row_offsets[i + 1] != row_offsets[i] + 1) continue;

        // Find common neighbors between u and v
        auto it_u = lower_bound(col_indices + row_offsets[i], col_indices + row_offsets[i + 1], i);
        auto it_v = lower_bound(col_indices + row_offsets[i], col_indices + row_offsets[i + 1], i);
        while (it_u != it_v && *it_u == i) {
            ++it_u;
        }
        if (it_u == it_v) continue;

        // Extract common neighbors as sets
        std::set<int> common_neighbors;
        while (it_u != it_v) {
            common_neighbors.insert(*it_u++);
        }

        // Count triangles involving vertex i
        for (auto j : common_neighbors) {
            if (j > i) {
                auto it_j = lower_bound(col_indices + row_offsets[j], col_indices + row_offsets[j + 1], i);
                auto it_k = lower_bound(col_indices + row_offsets[j], col_indices + row_offsets[j + 1], j);
                while (it_j != it_k && *it_j == j) {
                    ++it_j;
                }
                if (it_j == it_k) continue;

                // Extract common neighbors as sets
                std::set<int> common_neighbors_jk;
                while (it_j != it_k) {
                    common_neighbors_jk.insert(*it_j++);
                }

                // Check if there exists a neighbor k with common neighbors
                bool has_common_neighbors = false;
                for (auto l : common_neighbors_jk) {
                    if (adj[l].find(j) != adj[l].end()) {
                        has_common_neighbors = true;
                        break;
                    }
                }

                if (has_common_neighbors) {
                    total_triangles += 3LL;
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
