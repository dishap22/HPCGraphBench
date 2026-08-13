#include <iostream>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    int pass = 0;
    double changed = 1.0;

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        #pragma omp critical
        if (dist[u] + w < dist[v]) {
            dist[v] = std::min(dist[v], dist[u] + w);
            changed = 1.0;
        }
    }

    while (changed > 0.0 && pass < n - 1) {
        changed = 0.0;
        pass++;
        #pragma omp parallel for
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            #pragma omp critical
            if (dist[u] + w < dist[v]) {
                dist[v] = std::min(dist[v], dist[u] + w);
                changed = 1.0;
            }
        }
    }
}