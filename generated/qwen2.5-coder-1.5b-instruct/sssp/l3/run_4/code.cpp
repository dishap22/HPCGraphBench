#include <omp.h>
#include <algorithm>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for reduction(max:changed)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            dist[v] = std::min(dist[v], dist[u] + w);
            changed = true;
        }
    }

    bool changed = true;
    int pass = 0;
    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for reduction(max:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];
            if (dist[u] + w < dist[v]) {
                dist[v] = std::min(dist[v], dist[u] + w);
                changed = true;
            }
        }
        pass++;
    }
}