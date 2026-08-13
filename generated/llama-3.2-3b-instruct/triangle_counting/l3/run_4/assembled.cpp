#include <iostream>
#include <openmp.h>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; ++u) {
        int local_count = 0;
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        #pragma omp for schedule(static) reduction(+: local_count)
        for (; i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u]; ++i, ++j) {
            int a = col_indices[i];
            int b = col_indices[j];
            if (a > u && b > u) {
                while (i < row_offsets[u + 1] - row_offsets[u] && col_indices[i] <= b) {
                    if (col_indices[i] == b) {
                        local_count += 1;
                        ++i;
                    } else if (col_indices[i] < b) {
                        ++i;
                    } else {
                        break;
                    }
                }
                while (j < row_offsets[u + 1] - row_offsets[u] && col_indices[j] <= b) {
                    if (col_indices[j] == b) {
                        local_count += 1;
                        ++j;
                    } else if (col_indices[j] < b) {
                        ++j;
                    } else {
                        break;
                    }
                }
            }
        }
        #pragma omp atomic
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
