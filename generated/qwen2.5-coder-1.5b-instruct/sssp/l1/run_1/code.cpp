#include <iostream>
#include <vector>
#include <omp.h>

#define INFINITY 1e9

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        if (i == source) {
            dist[i] = 0;
        } else {
            dist[i] = INFINITY;
        }
    }

    // Use OpenMP to parallelize the Bellman-Ford algorithm
#pragma omp parallel for reduction(min: dist[])
    for (int k = 0; k < n - 1; ++k) {
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Relaxation step
            if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative cycles
    #pragma omp parallel for reduction(max: max_dist)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
            max_dist = std::max(max_dist, dist[v]);
        }
    }

    // If max_dist is still INFINITY, there is a negative cycle
    if (max_dist != INFINITY) {
        std::cout << "Graph contains a negative cycle." << std::endl;
    }
}