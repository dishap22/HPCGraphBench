#include <omp.h>
#include <iostream>

const int MAX_DISTANCE = numeric_limits<double>::max();

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = MAX_DISTANCE;
    }
    dist[source] = 0;

    // Relax edges multiple times
    for (int iter = 0; iter < n - 1; ++iter) {
        bool changed = false;
        #pragma omp parallel for reduction(min : dist)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] != MAX_DISTANCE && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // If no distance has changed, we're done
        if (!changed) break;
    }
}