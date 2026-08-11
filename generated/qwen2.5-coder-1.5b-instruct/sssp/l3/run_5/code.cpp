#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    #pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        if (i != source) {
            dist[i] = std::numeric_limits<double>::infinity();
        }
    }

    // Relaxation phase
    #pragma omp parallel for
    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}