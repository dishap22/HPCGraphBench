#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    std::vector<int> degree(n, 0);

    #pragma omp parallel for reduction(+:count)
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            degree[i]++;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            for (int k = j + 1; k < row_offsets[i + 1]; k++) {
                int u = col_indices[k];
                if (std::binary_search(col_indices + row_offsets[i], col_indices + row_offsets[i + 1], u)) {
                    count++;
                }
            }
        }
    }

    return count;
}