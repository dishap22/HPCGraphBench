#include <iostream>
#include <vector>
#include <numeric>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int v = start; v < end; ++v) {
            if (v > u) {
                int common_neighbors = std::upper_bound(col_indices + row_offsets[u], col_indices + row_offsets[u + 1], col_indices[v]) - col_indices;
                total_triangles += std::upper_bound(col_indices + row_offsets[v], col_indices + row_offsets[v + 1], col_indices + common_neighbors) - col_indices - common_neighbors;
            }
        }
    }
    return total_triangles;
}