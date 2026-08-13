#include <omp.h>
#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_lengths(n + 1);
    for (int i = 0; i < n; i++) {
        row_lengths[i + 1] = row_lengths[i] + row_offsets[i];
    }

    long long num_triangles = 0;
    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; i++) {
        int start = row_lengths[i];
        int end = row_lengths[i + 1];

        for (int j = start; j < end; j++) {
            int a = col_indices[j];
            for (int k = start; k < end; k++) {
                if (k != j) {
                    int b = col_indices[k];
                    if (a < b) {
                        int c = std::lower_bound(col_indices + row_lengths[a + 1], col_indices + end, b) - col_indices;
                        if (c != end && c != k) {
                            num_triangles++;
                        }
                    }
                }
            }
        }
    }

    return num_triangles;
}