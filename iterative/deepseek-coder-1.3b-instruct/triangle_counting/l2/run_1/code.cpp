#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + n);

    long long triangle_count = 0;

    #pragma omp parallel for reduction(+:triangle_count)
    for (int u = 0; u < n; ++u) {
        int row_start = row_offsets_vec[u];
        int row_end = row_offsets_vec[u + 1];

        for (int v = row_start; v < row_end; ++v) {
            int w_start = row_offsets_vec[col_indices_vec[v]];
            int w_end = row_offsets_vec[col_indices_vec[v] + 1];

            std::vector<int> w_indices(w_start, w_end);

            std::sort(w_indices.begin(), w_indices.end());

            int i = 0, j = 0;
            while (i < w_indices.size() && j < n) {
                if (w_indices[i] < col_indices_vec[v]) {
                    triangle_count += std::upper_bound(w_indices.begin(), w_indices.end(), col_indices_vec[u], col_indices_vec[v]) - w_indices.begin();
                    ++i;
                } else if (w_indices[i] > col_indices_vec[v]) {
                    ++j;
                } else {
                    triangle_count += std::upper_bound(w_indices.begin(), w_indices.end(), col_indices_vec[u], col_indices_vec[v]) - w_indices.begin();
                    ++i;
                    ++j;
                }
            }
        }
    }

    return triangle_count;
}