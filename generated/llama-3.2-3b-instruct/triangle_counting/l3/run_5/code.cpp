#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    int* neighbors = new int[n];
    for (int i = 0; i < n; i++) {
        neighbors[i] = col_indices[row_offsets[i] + 1];
    }

    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        long long count = 0;
        for (; i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u];) {
            int a = neighbors[u] + i;
            int b = neighbors[u + 1] + j;
            while (a < neighbors[u + 1] + i && b < neighbors[u + 1] + j) {
                if (a == b) {
                    count += 1;
                    a += 1;
                    b += 1;
                } else if (a < b) {
                    a += 1;
                } else {
                    j += 1;
                }
            }
            i += 1;
            j += 1;
        }
        #pragma omp critical
        {
            row_offsets[u + 1] += count;
        }
    }

    delete[] neighbors;
    return row_offsets[n];
}