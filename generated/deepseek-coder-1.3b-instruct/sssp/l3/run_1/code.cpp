#include <omp.h>
#include <algorithm>
#include <climits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            #pragma omp atomic
            dist[v] = std::min(dist[v], dist[u] + w);
        }
    }
}