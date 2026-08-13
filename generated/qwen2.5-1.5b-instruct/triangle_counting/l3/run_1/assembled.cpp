#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
#pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        long long local_count = 0;
        for (int v = 0; v < n; ++v) {
            // Check if v is greater than u and neighbor of u
            if (v > u && col_indices[u] <= row_offsets[v]) {
                // Find the first neighbor of u that is greater than v
                int i = col_indices[u];
                while (i < row_offsets[v] && col_indices[i] <= v) {
                    ++i;
                }
                // Find the first neighbor of v that is greater than v
                int j = col_indices[v];
                while (j < row_offsets[v] && col_indices[j] <= v) {
                    ++j;
                }
                // Count common neighbors
                while (i < row_offsets[v] && j < row_offsets[v] && col_indices[i] == col_indices[j]) {
                    ++local_count;
                    ++i;
                    ++j;
                }
            }
        }
        count += local_count;
    }
    return count;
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
