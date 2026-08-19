#include <iostream>
#include <vector>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int v = start; v < end; ++v) {
            if (v > u) {
                int common_neighbors = 0;
                int i = start;
                int j = v;
                while (i < end && j < end) {
                    while (i < row_offsets[u] || (col_indices[i] < col_indices[j] && col_indices[i] < row_offsets[v])) {
                        ++i;
                    }
                    while (j < row_offsets[v] || (col_indices[j] < col_indices[i] && col_indices[j] < row_offsets[u])) {
                        ++j;
                    }
                    if (i >= row_offsets[u] && j >= row_offsets[v]) {
                        ++common_neighbors;
                    }
                }
                total_triangles += common_neighbors;
            }
        }
    }
    return total_triangles;
}