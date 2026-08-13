#include <omp.h>
#include <iostream>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    #pragma omp parallel for reduction(+:triangle_count)
    for (int i = 0; i < n; ++i) {
        // Count triangles involving vertex i
        for (int j = 0; j < row_offsets[i + 1] - row_offsets[i]; ++j) {
            int v = col_indices[2 * j];
            if (v == i || v > i) continue;

            // Check if there exists another vertex w such that (i, v), (i, w), (w, v) form a triangle
            for (int k = 0; k < row_offsets[v + 1] - row_offsets[v]; ++k) {
                int u = col_indices[2 * k + 1];
                if (u == i || u > i) continue;

                // If all three vertices are distinct, increment the triangle counter
                if (col_indices[2 * k] != col_indices[2 * k + 1]) {
                    triangle_count++;
                }
            }
        }
    }

    return triangle_count;
}

// Example usage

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
