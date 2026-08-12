#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;

    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int local_count = 0;
        int i = row_offsets[u];
        int j = row_offsets[u + 1];

        for (int v = i; v < j; v++) {
            while (col_indices[v] > u && col_indices[v + 1] > u) {
                int a = col_indices[v];
                int b = col_indices[v + 1];

                if (a == b) {
                    local_count++;
                    v++;
                } else if (a < b) {
                    v++;
                } else {
                    v++;
                }
            }
        }

        #pragma omp atomic
        count += local_count;
    }

    return count;
}