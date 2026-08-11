#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

void ssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for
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