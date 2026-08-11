#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    for (int i = 0; i < n; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0.0;

    // Relax edges repeatedly
    for (int i = 0; i < n - 1; i++) {
        #pragma omp parallel for
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative-weight cycles
    for (int j = 0; j < m; j++) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];

        if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
            std::cerr << "Negative-weight cycle detected" << std::endl;
            exit(1);
        }
    }
}