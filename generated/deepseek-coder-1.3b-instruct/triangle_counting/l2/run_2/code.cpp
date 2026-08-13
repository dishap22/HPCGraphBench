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