#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[n] - row_offsets[u + 1];
        for (int k = 0; k < i; k++) {
            int a = col_indices[u * i + k];
            for (int l = 0; l < j; l++) {
                int b = col_indices[(u + 1) * j + l];
                if (a < b) {
                    int temp = a;
                    a = b;
                    b = temp;
                }
                if (a <= b) {
                    count += 1;
                }
            }
        }
    }
    return count;
}