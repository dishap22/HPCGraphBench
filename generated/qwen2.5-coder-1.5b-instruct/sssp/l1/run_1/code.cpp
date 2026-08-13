#include <iostream>
#include <vector>
#include <omp.h>

#define INFINITY 1e9

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        if (i != source) {
            dist[i] = INFINITY;
        }
    }

    // Set the distance of the source vertex to 0
    dist[source] = 0;

    // Use OpenMP to perform the Bellman-Ford algorithm in parallel
#pragma omp parallel for reduction(min:dist[])
    for (int k = 0; k < n - 1; ++k) {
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
    #pragma omp parallel for reduction(max:dist[])
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (dist[u] + w < dist[v]) {
            std::cout << "Graph contains a negative cycle." << std::endl;
            return;
        }
    }
}