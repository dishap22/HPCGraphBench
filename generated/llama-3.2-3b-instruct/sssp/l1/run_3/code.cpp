#include <iostream>
#include <cmath>
#include <algorithm>

#define INF 1e18

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[source] = 0.0;

    // Relax edges repeatedly
    for (int i = 0; i < n - 1; i++) {
        #pragma omp parallel for
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] != INF && dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative-weight cycles
    for (int j = 0; j < m; j++) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];

        if (dist[u] != INF && dist[v] > dist[u] + w) {
            std::cerr << "Negative-weight cycle detected" << std::endl;
            exit(1);
        }
    }
}