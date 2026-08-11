#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

void ssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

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
    #pragma omp parallel for
    for (int j = 0; j < m; j++) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];
        if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
            std::cout << "Negative-weight cycle detected at edge (" << u << ", " << v << ")" << std::endl;
            return;
        }
    }
}