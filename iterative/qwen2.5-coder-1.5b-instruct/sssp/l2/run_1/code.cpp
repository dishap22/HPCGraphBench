#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const double INF = std::numeric_limits<double>::infinity();
    bool changed;

    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        dist[i] = INF;
    }
    dist[source] = 0;

    // Perform n-1 iterations of Bellman-Ford
    for (int k = 0; k < n - 1; ++k) {
        changed = false;
        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // If no changes were made in this iteration, the graph is acyclic
        if (!changed) break;
    }
}