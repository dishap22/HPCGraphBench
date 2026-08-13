#include <iostream>
#include <vector>
#include <omp.h>

#define INFINITY 1e18

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];
        if (dist[u] + w < dist[v]) {
            #pragma omp atomic
            dist[v] = dist[u] + w;
        }
    }
}