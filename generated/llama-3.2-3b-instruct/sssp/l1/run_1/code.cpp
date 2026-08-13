#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    std::fill(dist, dist + n, std::numeric_limits<double>::infinity());

    // Set the distance to the source vertex to 0
    dist[source] = 0.0;

    // Create a parallel region
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            // Relax edges
            double new_dist = dist[u] + w;
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
            }
        }
    }

    // Check for negative-weight cycles
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            // If a shorter path is found, relax the edge
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}