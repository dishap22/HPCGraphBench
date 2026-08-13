#include <iostream>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int local_count = 0;
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        while (i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u]) {
            int a = col_indices[i];
            int b = col_indices[j];
            if (a > u && b > u) {
                while (i < row_offsets[u + 1] - row_offsets[u] && col_indices[i] <= u) {
                    i++;
                }
                while (j < row_offsets[u + 1] - row_offsets[u] && col_indices[j] <= u) {
                    j++;
                }
                while (i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u]) {
                    if (a == b) {
                        local_count++;
                        i++;
                        j++;
                    } else if (a < b) {
                        i++;
                    } else {
                        j++;
                    }
                }
            }
        }
        count += local_count;
    }
    return count;
}