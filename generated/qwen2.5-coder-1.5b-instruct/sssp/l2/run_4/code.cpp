#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

#define INFINITY 1e9

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    // Perform n-1 iterations of Bellman-Ford
    #pragma omp parallel for schedule(static)
    for (int k = 0; k < n - 1; ++k) {
        bool changed = false;
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Check if relaxing the edge (u, v, w) would decrease the distance to v
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // If no distance changes in this iteration, terminate early
        if (!changed) {
            break;
        }
    }
}