#include <iostream>
#include <openmp.h>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; ++u) {
        int local_count = 0;
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        #pragma omp for schedule(static) reduction(+: local_count)
        for (; i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u]; ++i, ++j) {
            int a = col_indices[i];
            int b = col_indices[j];
            if (a > u && b > u) {
                while (i < row_offsets[u + 1] - row_offsets[u] && col_indices[i] <= b) {
                    if (col_indices[i] == b) {
                        local_count += 1;
                        ++i;
                    } else if (col_indices[i] < b) {
                        ++i;
                    } else {
                        break;
                    }
                }
                while (j < row_offsets[u + 1] - row_offsets[u] && col_indices[j] <= b) {
                    if (col_indices[j] == b) {
                        local_count += 1;
                        ++j;
                    } else if (col_indices[j] < b) {
                        ++j;
                    } else {
                        break;
                    }
                }
            }
        }
        #pragma omp atomic
        count += local_count;
    }
    return count;
}