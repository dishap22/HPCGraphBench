#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        for (int j = start; j < end; j++) {
            int vertex1 = col_indices[j];

            for (int k = start; k < end; k++) {
                if (k == j) continue;

                int vertex2 = col_indices[k];

                if (vertex1 < vertex2) {
                    int lower_bound = std::lower_bound(col_indices + start, col_indices + end, vertex2) - col_indices;
                    int upper_bound = std::upper_bound(col_indices + start, col_indices + end, vertex1) - col_indices;

                    num_triangles += upper_bound - lower_bound;
                }
            }
        }
    }

    return num_triangles;
}