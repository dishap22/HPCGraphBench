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
                int start_v = row_offsets[v];
                int end_v = row_offsets[v + 1];
                for (int w = start_v; w < end_v; ++w) {
                    if (w > v) {
                        int common_neighbors = std::upper_bound(col_indices + u, col_indices + n, col_indices[w]) - col_indices;
                        total_triangles += common_neighbors;
                    }
                }
            }
        }
    }
    return total_triangles;
}