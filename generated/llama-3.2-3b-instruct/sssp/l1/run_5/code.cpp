#include <iostream>
#include <cmath>
#include <algorithm>

#define INF 1e100

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    std::fill(dist, dist + n, INF);

    // Set the distance to the source vertex to 0
    dist[source] = 0.0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            // Relax the edge (u, v) if the distance to v can be improved
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative-weight cycles
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            // If the distance to v can still be improved, there is a negative-weight cycle
            if (dist[u] + w < dist[v]) {
                std::cerr << "Negative-weight cycle detected" << std::endl;
                exit(1);
            }
        }
    }
}