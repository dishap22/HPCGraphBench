#include <iostream>
#include <vector>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; row_offsets[i + 1] - row_offsets[i] != 0; j++) {
            int k = col_indices[j];
            for (int l = row_offsets[k]; row_offsets[k + 1] - row_offsets[k] != 0; l++) {
                int m = col_indices[l];
                if (m < k) {
                    count += row_offsets[i + 1] - row_offsets[i];
                }
            }
        }
    }
    return count;
}