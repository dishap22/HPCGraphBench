#include <omp.h>
#include <vector>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int infinity = std::numeric_limits<double>::infinity();

    // Initialize distances to infinity except for the source node
    for (int v = 0; v < n; ++v) {
        dist[v] = infinity;
    }
    dist[source] = 0;

    bool changed = true;
    int pass = 0;

    while (changed && pass < n - 1) {
        changed = false;

        #pragma omp parallel for reduction(+:changed)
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