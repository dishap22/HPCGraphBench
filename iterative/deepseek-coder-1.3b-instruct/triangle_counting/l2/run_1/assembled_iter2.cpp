#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + n);

    long long triangle_count = 0;

    #pragma omp parallel for reduction(+:triangle_count)
    for (int v = 0; v < n; ++v) {
        int start = row_offsets_vec[v];
        int end = row_offsets_vec[v + 1];

        for (int i = start; i < end; ++i) {
            int u = col_indices_vec[v];
            int w = col_indices_vec[i];

            int common_neighbors = 0;

            // Find common neighbors of u and w
            auto it1 = std::set_intersection(row_offsets_vec.begin() + u + 1, row_offsets_vec.begin() + v,
                                             row_offsets_vec.begin() + v + 1, row_offsets_vec.begin() + w,
                                             col_indices_vec.begin() + u + 1, col_indices_vec.begin() + w);
            common_neighbors = it1 - (col_indices_vec.begin() + u + 1);

            // Find common neighbors of u and w
            auto it2 = std::set_intersection(row_offsets_vec.begin() + v + 1, row_offsets_vec.begin() + w,
                                             row_offsets_vec.begin() + w + 1, row_offsets_vec.begin() + u,
                                             col_indices_vec.begin() + v + 1, col_indices_vec.begin() + u);
            common_neighbors += it2 - (col_indices_vec.begin() + v + 1);

            triangle_count += common_neighbors / 2;
        }
    }

    return triangle_count;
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
