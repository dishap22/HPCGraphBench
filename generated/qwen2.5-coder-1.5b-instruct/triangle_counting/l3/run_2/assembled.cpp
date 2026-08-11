#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;

    // Parallelize the outer loop over vertices
#pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        // Find the first neighbor of u that is greater than u
        int i = 0;
        while (i < row_offsets[u] && col_indices[row_offsets[u]] <= u) {
            ++i;
        }

        // Find the first neighbor of v that is greater than v
        int j = 0;
        while (j < row_offsets[u + 1] && col_indices[row_offsets[u + 1]] <= u) {
            ++j;
        }

        // Merge-style intersection of the two sorted neighbor lists
        while (i < row_offsets[u] && j < row_offsets[u + 1]) {
            int a = col_indices[row_offsets[u] + i];
            int b = col_indices[row_offsets[u + 1] + j];

            if (a == b) {
                count += 1;
                ++i;
                ++j;
            } else if (a < b) {
                ++i;
            } else {
                ++j;
            }
        }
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
