#include <omp.h>
#include <atomic>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for reduction(+:changed)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            std::atomic<double>& d_v = dist[v];
            bool success = d_v.compare_exchange_strong(d_v.load(), dist[u] + w);
            if (success) {
                changed = true;
            }
        }
    }

    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];
            if (dist[u] + w < dist[v]) {
                std::atomic<double>& d_v = dist[v];
                bool success = d_v.compare_exchange_strong(d_v.load(), dist[u] + w);
                if (success) {
                    changed = true;
                }
            }
        }
        pass++;
    }
}