#include <iostream>
#include <vector>
#include <numeric>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int v = u + 1; v < n; ++v) {
            int v_start = row_offsets[v];
            int v_end = row_offsets[v + 1];
            int common_neighbors = std::upper_bound(col_indices + start, col_indices + end, col_indices + v_start, std::greater<int>()) - col_indices;
            total_triangles += common_neighbors - v_start;
        }
    }
    return total_triangles;
}