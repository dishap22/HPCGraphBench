#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

#define INFINITY std::numeric_limits<double>::infinity()

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    for (int i = 0; i < n - 1; i++) {
        #pragma omp parallel for schedule(static)
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];
            if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
            std::cout << "Graph contains negative-weight cycle" << std::endl;
            exit(0);
        }
    }
}