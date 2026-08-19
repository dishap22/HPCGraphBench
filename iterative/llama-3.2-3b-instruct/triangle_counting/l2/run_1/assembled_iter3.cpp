#include <iostream>
#include <algorithm>
#include <vector>
#include <numeric>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+: total_triangles)
    for (int v = 0; v < n; ++v) {
        int v_offset = row_offsets[v];
        int v_end = row_offsets[v + 1];
        int common_neighbors = 0;
        #pragma omp parallel for reduction(max:common_neighbors)
        for (int w = v + 1; w < v_end; ++w) {
            int w_offset = row_offsets[w];
            int w_end = row_offsets[w + 1];
            auto it = std::upper_bound(col_indices + v_offset, col_indices + v_end, col_indices[w]);
            auto jt = std::upper_bound(col_indices + w_offset, col_indices + w_end, col_indices[w]);
            common_neighbors = std::max(common_neighbors, static_cast<long long>(std::distance(it, jt)));
        }
        total_triangles += (v_end - v) * common_neighbors;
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
