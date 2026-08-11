#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances
    for (int i = 0; i < n; ++i) {
        dist[i] = DBL_MAX;
    }
    dist[source] = 0;

    // Parallel outer loop
#pragma omp parallel for schedule(dynamic)
    for (int i = 1; i < n; ++i) {
        // Parallel inner loop
#pragma omp parallel for schedule(dynamic)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}