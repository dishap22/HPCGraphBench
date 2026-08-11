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
        for (int k = 0; k < i; k++) {
            int a = neighbors[u][k];
            int b = neighbors[u + 1][j];
            while (a < b) {
                if (a == b) {
                    count += 1;
                    j += 1;
                } else if (a < b) {
                    j += 1;
                } else {
                    a += 1;
                }
            }
        }
    }

    delete[] neighbors;
    return count;
}