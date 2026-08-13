#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + n);

    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; u++) {
        int row_offset_u = row_offsets_vec[u];
        int row_offset_u_plus_1 = row_offsets_vec[u + 1];

        for (int v = row_offset_u; v < row_offset_u_plus_1; v++) {
            int w = col_indices_vec[v];

            if (w > u) {
                int common_neighbors = 0;
                int end = std::lower_bound(col_indices_vec.begin() + row_offset_u_plus_1, col_indices_vec.begin() + row_offset_u_plus_1, w) - col_indices_vec.begin();

                common_neighbors = std::upper_bound(col_indices_vec.begin() + row_offset_u, col_indices_vec.begin() + end, u) - (col_indices_vec.begin() + row_offset_u);
                common_neighbors -= std::lower_bound(col_indices_vec.begin() + row_offset_u, col_indices_vec.begin() + end, w) - (col_indices_vec.begin() + row_offset_u);

                total_triangles += common_neighbors;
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
