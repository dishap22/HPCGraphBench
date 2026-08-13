#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

void ssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        dist[dst[i]] = std::min(dist[dst[i]], dist[src[i]] + weight[i]);
    }
}