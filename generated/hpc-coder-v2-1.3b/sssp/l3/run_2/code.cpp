#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        #pragma omp critical
        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
        }
    }
}