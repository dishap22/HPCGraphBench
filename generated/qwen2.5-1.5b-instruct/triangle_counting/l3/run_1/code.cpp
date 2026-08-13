#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
#pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        long long local_count = 0;
        for (int v = 0; v < n; ++v) {
            // Check if v is greater than u and neighbor of u
            if (v > u && col_indices[u] <= row_offsets[v]) {
                // Find the first neighbor of u that is greater than v
                int i = col_indices[u];
                while (i < row_offsets[v] && col_indices[i] <= v) {
                    ++i;
                }
                // Find the first neighbor of v that is greater than v
                int j = col_indices[v];
                while (j < row_offsets[v] && col_indices[j] <= v) {
                    ++j;
                }
                // Count common neighbors
                while (i < row_offsets[v] && j < row_offsets[v] && col_indices[i] == col_indices[j]) {
                    ++local_count;
                    ++i;
                    ++j;
                }
            }
        }
        count += local_count;
    }
    return count;
}