#include <iostream>
#include <numeric>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int col = col_indices[j];
            for (int k = start; k < end; k++) {
                if (col_indices[k] == col) {
                    count += end - row_offsets[i + 1];
                }
            }
        }
    }
    return count / 6;
}