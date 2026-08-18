#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    std::vector<int> neighbor_counts(n, 0);

    // Count the number of neighbors for each vertex
    for (int i = 0; i < n; ++i) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; ++j) {
            neighbor_counts[col_indices[j]]++;
        }
    }

    // Count the triangles
    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (neighbor_counts[i] > 0 && neighbor_counts[j] > 0) {
                int common_neighbors = 0;
                int start = row_offsets[i];
                int end = row_offsets[i + 1];
                for (int k = start; k < end; ++k) {
                    if (col_indices[k] > j) {
                        break;
                    }
                    if (neighbor_counts[col_indices[k]] > 0) {
                        common_neighbors++;
                    }
                }
                total_triangles += common_neighbors * (common_neighbors - 1) / 2;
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
