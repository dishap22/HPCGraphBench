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
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Update distance if a shorter path is found
            if (dist[u] + w < dist[v]) {
                #pragma omp critical
                {
                    dist[v] = dist[u] + w;
                }
            }
        }
    }

    // Check for negative cycles
    bool hasNegativeCycle = false;
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; ++i) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (dist[u] + w < dist[v]) {
            hasNegativeCycle = true;
            break;
        }
    }

    // If there's a negative cycle, print "negative cycle detected"
    if (hasNegativeCycle) {
        std::cout << "negative cycle detected" << std::endl;
    } else {
        // Print the shortest distances
        for (int i = 0; i < n; ++i) {
            std::cout << "Shortest distance from " << source << " to " << i << ": " << dist[i] << std::endl;
        }
    }
}