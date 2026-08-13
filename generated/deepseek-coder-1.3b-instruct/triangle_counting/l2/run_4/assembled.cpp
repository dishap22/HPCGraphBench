#include <omp.h>
#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> inv_offsets(row_offsets, row_offsets + n + 1);
    std::sort(inv_offsets.begin(), inv_offsets.end());

    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int v = 0; v < n; ++v) {
        int start = row_offsets[v];
        int end = row_offsets[v + 1];

        for (int i = start; i < end; ++i) {
            int u = col_indices[i];

            if (u > v) {
                int j = std::upper_bound(inv_offsets.begin() + start, inv_offsets.begin() + end, u) - inv_offsets.begin();
                int k = std::binary_search(inv_offsets.begin() + start, inv_offsets.begin() + end, v);

                if (k && j < end) {
                    num_triangles += std::min(u, j) - start + 1;
                }
            }
        }
    }

    return num_triangles;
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
