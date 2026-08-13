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
            bool updated = atomicDistV.compare_exchange_strong(dist[v], dist[u] + w);
            if (updated) {
                #pragma omp atomic
                changed = true;
            }
        }
    }

    // Check for negative cycles
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            std::cout << "Negative cycle detected!" << std::endl;
            return;
        }
    }
}