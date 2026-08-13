#include <omp.h>
#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_offsets_vec(row_offsets, row_offsets + n + 1);
    std::vector<int> col_indices_vec(col_indices, col_indices + 2 * n);

    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        int start = row_offsets_vec[i];
        int end = row_offsets_vec[i + 1];

        for (int j = start; j < end; ++j) {
            int vertex1 = col_indices_vec[j];

            for (int k = start; k < end; ++k) {
                if (k == j) continue;

                int vertex2 = col_indices_vec[k];

                if (vertex1 < vertex2) {
                    int lower_bound = std::lower_bound(col_indices_vec.begin() + start, col_indices_vec.begin() + end, vertex2) - col_indices_vec.begin();
                    int upper_bound = std::upper_bound(col_indices_vec.begin() + start, col_indices_vec.begin() + end, vertex1) - col_indices_vec.begin();

                    num_triangles += upper_bound - lower_bound;
                }
            }
        }
    }

    return num_triangles;
}