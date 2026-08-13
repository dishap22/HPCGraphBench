#include <vector>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    for (int i = 0; i < n; ++i) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        double old_dist = dist[v];
        double new_dist = dist[u] + w;

        #pragma omp atomic
        dist[v] = std::min(old_dist, new_dist);
    }
}