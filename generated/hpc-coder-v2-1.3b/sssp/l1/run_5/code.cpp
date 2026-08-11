#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

void ssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize the distance array with infinity for unreachable vertices
    for (int i = 0; i < n; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
    }

    // Set the distance of the source vertex to 0
    dist[source] = 0;

    // Apply relaxation steps for m times
    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        // Apply the relaxation step for each edge
        for (int j = 0; j < n; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];
            if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}