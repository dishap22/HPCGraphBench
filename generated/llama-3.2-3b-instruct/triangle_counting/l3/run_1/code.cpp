#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int local_count = 0;
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        while (i < col_indices[2 * u] && j < col_indices[2 * u + 1]) {
            int a = col_indices[i];
            int b = col_indices[j];
            if (a == b) {
                local_count++;
                i++;
                j++;
            } else if (a < b) {
                i++;
            } else {
                j++;
            }
        }
        #pragma omp atomic inc
        count += local_count;
    }
    return count;
}