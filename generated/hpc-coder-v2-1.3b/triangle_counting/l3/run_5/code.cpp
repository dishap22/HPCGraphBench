#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            int i = col_indices[v];
            int j = col_indices[v + 1];
            while (i < j) {
                if (col_indices[i] > u && col_indices[i] < v) {
                    count++;
                }
                i++;
            }
        }
    }
    return count;
}