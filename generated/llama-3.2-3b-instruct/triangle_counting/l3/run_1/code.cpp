#include <iostream>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[n] - row_offsets[u + 1];
        int i_start = 0, j_start = 0;
        while (i_start < i && j_start < j) {
            int a = col_indices[row_offsets[u] + i_start];
            int b = col_indices[row_offsets[u + 1] + j_start];
            if (a < b) {
                if (a > u) {
                    i_start++;
                }
            } else if (a > b) {
                j_start++;
            } else {
                count += 2;
                i_start++;
                j_start++;
            }
        }
    }
    return count;
}