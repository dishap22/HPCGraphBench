#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + n);

    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int v = 0; v < n; ++v) {
        int start = row_offsets_vec[v];
        int end = row_offsets_vec[v + 1];

        for (int i = start; i < end; ++i) {
            int u = col_indices_vec[v];
            int w = col_indices_vec[i];

            int common_neighbors = 0;
            int left = std::lower_bound(col_indices_vec.begin() + start, col_indices_vec.begin() + end, u) - col_indices_vec.begin();
            int right = std::lower_bound(col_indices_vec.begin() + start, col_indices_vec.begin() + end, w) - col_indices_vec.begin();

            common_neighbors = right - left;

            total_triangles += common_neighbors * (common_neighbors - 1) / 2;
        }
    }

    return total_triangles;
}