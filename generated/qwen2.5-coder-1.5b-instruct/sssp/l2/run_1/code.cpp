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

    // Perform n-1 iterations of the Bellman-Ford algorithm
    for (int pass = 0; pass < n - 1; ++pass) {
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Relax the edge (u, v, w)
            if (dist[u] + w < dist[v]) {
                #pragma omp critical
                {
                    dist[v] = dist[u] + w;
                }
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
            std::cerr << "Graph contains a negative cycle." << std::endl;
            return;
        }
    }
}