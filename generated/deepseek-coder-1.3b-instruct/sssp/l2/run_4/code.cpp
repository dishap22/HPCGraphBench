#include <iostream>
#include <vector>
#include <omp.h>
#define INFINITY 1e9

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        #pragma omp critical
        {
            if (dist[u] != INFINITY && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}