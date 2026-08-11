#include <iostream>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    int* row_ptr = row_offsets;
    int* col_ptr = col_indices;

    for (int i = 0; i < n; i++) {
        int* row = row_ptr + i;
        int* end = row + row_offsets[i + 1] - row_offsets[i];
        for (int j = 0; j < row_offsets[i + 1] - row_offsets[i]; j++) {
            int col = col_ptr[j];
            for (int k = row_offsets[i]; k < row_offsets[i + 1]; k++) {
                if (row[k] == col) {
                    count += end - row + 1;
                }
            }
        }
    }

    return count / 6;
}