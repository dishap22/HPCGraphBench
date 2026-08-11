#include <iostream>
#include <vector>
#include <omp.h>

#define INFINITY std::numeric_limits<double>::max()

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances
    for (int i = 0; i < n; ++i) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    // Perform n-1 iterations of Bellman-Ford's algorithm
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n - 1; ++i) {
        #pragma omp parallel for schedule(static)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative cycles
    #pragma omp parallel for schedule(static)
    for (int j = 0; j < m; ++j) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];

        if (dist[u] + w < dist[v]) {
            std::cerr << "Negative cycle detected!" << std::endl;
            return;
        }
    }
}