#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for reduction(min:dist[*])
    for (int i = 0; i < n; ++i) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    for (int i = 1; i < n; ++i) {
        #pragma omp parallel for reduction(min:dist[*])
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