#include <omp.h>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total = 0;

    #pragma omp parallel for schedule(dynamic, 64) reduction(+:total)
    for (int u = 0; u < n; u++) {
        int u_start = row_offsets[u];
        int u_end = row_offsets[u + 1];

        for (int idx = u_start; idx < u_end; idx++) {
            int v = col_indices[idx];
            if (v <= u) continue;

            int v_start = row_offsets[v];
            int v_end = row_offsets[v + 1];

            // find first neighbor of u that is > v
            int i = static_cast<int>(std::upper_bound(col_indices + u_start, col_indices + u_end, v) - col_indices);
            // find first neighbor of v that is > v
            int j = static_cast<int>(std::upper_bound(col_indices + v_start, col_indices + v_end, v) - col_indices);

            while (i < u_end && j < v_end) {
                int a = col_indices[i];
                int b = col_indices[j];
                if (a == b) {
                    total++;
                    i++;
                    j++;
                } else if (a < b) {
                    i++;
                } else {
                    j++;
                }
            }
        }
    }

    return total;
}
