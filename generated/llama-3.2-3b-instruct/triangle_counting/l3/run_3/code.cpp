#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[n] - row_offsets[u + 1];
        int count = 0;
        #pragma omp parallel for reduction(+: count)
        for (int k = 0; k < i; k++) {
            int a = col_indices[u * i + k];
            int b = col_indices[(u + 1) * i + k];
            while (a < b) {
                if (a < b) {
                    int c = row_offsets[a + 1] - row_offsets[a];
                    int d = row_offsets[b + 1] - row_offsets[b];
                    int idx_a = (a + 1) * i + c;
                    int idx_b = (b + 1) * i + d;
                    if (col_indices[idx_a] == col_indices[idx_b]) {
                        count += 1;
                        a += c;
                        b += d;
                    } else if (col_indices[idx_a] < col_indices[idx_b]) {
                        a += c;
                    } else {
                        b += d;
                    }
                } else {
                    break;
                }
            }
        }
    }
    return count;
}