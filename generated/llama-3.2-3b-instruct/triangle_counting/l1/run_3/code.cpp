#include <iostream>
#include <vector>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int col = col_indices[j];
            for (int k = row_offsets[col]; k < row_offsets[col + 1]; k++) {
                int edge_col = col_indices[k];
                if (edge_col != i && edge_col != col) {
                    count += row_offsets[edge_col];
                }
            }
        }
    }
    return count;
}