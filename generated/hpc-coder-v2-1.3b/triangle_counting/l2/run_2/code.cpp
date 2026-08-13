#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int v = col_indices[j];
            int u = col_indices[j - 1];
            int w = col_indices[j + 1];
            if (u < v && v < w) {
                int common_neighbors_u_v = upper_bound(col_indices + start, col_indices + end, w) - lower_bound(col_indices + start, col_indices + end, w);
                int common_neighbors_v_w = upper_bound(col_indices + start, col_indices + end, u) - lower_bound(col_indices + start, col_indices + end, u);
                total_triangles += common_neighbors_u_v * common_neighbors_v_w;
            }
        }
    }
    return total_triangles;
}
<jupyter_output>
<empty_output>