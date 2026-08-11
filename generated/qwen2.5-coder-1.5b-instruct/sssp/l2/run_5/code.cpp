#include <iostream>
#include <vector>
#include <omp.h>

#define INFINITY 1e9

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    // Perform n-1 iterations of Bellman-Ford
    for (int k = 0; k < n - 1; ++k) {
#pragma omp parallel for reduction(min:dist[])
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative cycles
    bool hasNegativeCycle = false;
#pragma omp parallel for reduction(max:hasNegativeCycle)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (dist[u] + w < dist[v]) {
            hasNegativeCycle = true;
            break;
        }
    }

    if (hasNegativeCycle) {
        std::cout << "Graph contains a negative cycle." << std::endl;
    } else {
        std::cout << "Shortest paths:" << std::endl;
        for (int i = 0; i < n; ++i) {
            std::cout << "Vertex " << i << ": " << dist[i] << std::endl;
        }
    }
}