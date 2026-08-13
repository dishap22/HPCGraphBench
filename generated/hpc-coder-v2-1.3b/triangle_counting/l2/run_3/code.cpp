#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int v = 0; v < n; v++) {
        int start = row_offsets[v];
        int end = row_offsets[v + 1];
        for (int i = start; i < end; i++) {
            int u = col_indices[i];
            int start_u = row_offsets[u];
            int end_u = row_offsets[u + 1];
            for (int j = start_u; j < end_u; j++) {
                int w = col_indices[j];
                if (w > v) {
                    int start_w = row_offsets[w];
                    int end_w = row_offsets[w + 1];
                    int common_neighbors = 0;
                    int i_start = max(start, start_u);
                    int i_end = min(end, end_u);
                    int j_start = max(start_u, start);
                    int j_end = min(end_u, end);
                    for (int k = i_start; k < i_end; k++) {
                        if (binary_search(col_indices + j_start, col_indices + j_end, col_indices[k])) {
                            common_neighbors++;
                        }
                    }
                    total_triangles += common_neighbors * (common_neighbors - 1) * (common_neighbors - 2) / 6;
                }
            }
        }
    }
    return total_triangles;
}