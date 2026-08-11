#include <iostream>
#include <cmath>
#include <algorithm>

#define INF 1e100

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    dist[source] = 0.0;

    // Relax edges repeatedly
    #pragma omp parallel for
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            double d = dist[src[j]] + weight[j];
            if (d < dist[dst[j]]) {
                dist[dst[j]] = d;
            }
        }
    }

    // Check for negative-weight cycles
    for (int j = 0; j < m; j++) {
        double d = dist[src[j]] + weight[j];
        if (d < dist[dst[j]]) {
            std::cerr << "Negative-weight cycle detected" << std::endl;
            exit(1);
        }
    }
}