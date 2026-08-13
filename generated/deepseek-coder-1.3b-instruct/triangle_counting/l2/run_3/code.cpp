#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + n);

    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        int row_start = row_offsets_vec[u];
        int row_end = row_offsets_vec[u + 1];

        for (int v = row_start; v < row_end; ++v) {
            int w = col_indices_vec[u];

            // Find common neighbours of u and v
            auto it1 = std::lower_bound(row_offsets_vec.begin() + u + 1, row_offsets_vec.begin() + row_end, w);
            auto it2 = std::lower_bound(row_offsets_vec.begin() + row_start, it1, w);

            int common_neighbors = std::distance(it1, it2);

            // Subtract 1 because each triangle is counted exactly once
            total_triangles += common_neighbors - (common_neighbors > 0 ? 1 : 0);
        }
    }

    return total_triangles;
}