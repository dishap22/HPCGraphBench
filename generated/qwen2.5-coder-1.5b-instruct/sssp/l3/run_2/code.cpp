#include <omp.h>
#include <atomic>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            std::atomic<double>& atomicDistV = dist[v];
            bool success = atomic_distV.compare_exchange_strong(dist[v], dist[u] + w);
            if (success) {
                #pragma omp atomic
                changed = true;
            }
        }
    }

    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];
            if (dist[u] + w < dist[v]) {
                std::atomic<double>& atomicDistV = dist[v];
                bool success = atomic_distV.compare_exchange_strong(dist[v], dist[u] + w);
                if (success) {
                    #pragma omp atomic
                    changed = true;
                }
            }
        }
        pass++;
    }
}