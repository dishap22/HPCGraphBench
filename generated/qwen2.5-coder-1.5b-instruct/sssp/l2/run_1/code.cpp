#include <iostream>
#include <vector>
#include <omp.h>

const double INFINITY = 1e9;

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    // Perform multiple iterations of Bellman-Ford
    #pragma omp parallel for schedule(static)
    for (int k = 0; k < n - 1; ++k) {
        bool changed = false;
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];
            if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
        // If no changes were made in this iteration, terminate early
        if (!changed) break;
    }
}