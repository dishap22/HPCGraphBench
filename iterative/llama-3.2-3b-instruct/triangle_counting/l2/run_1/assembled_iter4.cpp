#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        int left = row_offsets[u];
        int right = row_offsets[u + 1];
        for (int v = left + 1; v < right; ++v) {
            int common_neighbors = 0;
            int jt = std::upper_bound(col_indices + v, col_indices + row_offsets[u + 1], row_offsets[u + 1] - 1, std::greater<int>()) - col_indices;
            for (int it = std::lower_bound(col_indices + v, col_indices + row_offsets[u + 1], row_offsets[u]) - col_indices; it != jt; ++it) {
                if (col_indices[*it] < row_offsets[u + 1]) {
                    common_neighbors = std::max(common_neighbors, static_cast<long long>(std::distance(col_indices + *it, std::upper_bound(col_indices + v, col_indices + row_offsets[u + 1], *it, std::greater<int>())) - col_indices));
                }
            }
            total_triangles += common_neighbors;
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
