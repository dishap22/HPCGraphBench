#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for reduction(+:dist)
    for (int i = 0; i < n; ++i) {
        dist[i] = INT_MAX;
    }

    dist[source] = 0;

    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < m; ++j) {
            if (src[j] != -1 && dst[j] != -1 && dist[src[j]] + weight[j] < dist[dst[j]]) {
                dist[dst[j]] = dist[src[j]] + weight[j];
            }
        }
    }
}