#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
            int v = col_indices[i];
            for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
                if (col_indices[j] > v) {
                    int a = col_indices[i];
                    int b = col_indices[j];
                    if (a == b) {
                        #pragma omp atomic
                        count++;
                    }
                }
            }
        }
    }
    return count;
}