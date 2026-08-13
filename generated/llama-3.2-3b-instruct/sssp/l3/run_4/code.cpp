#include <iostream>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    int pass = 0;
    bool changed = true;

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (dist[u] + w < dist[v]) {
            #pragma omp atomic
            dist[v] = std::min(dist[v], dist[u] + w);
            changed = true;
        }
    }

    while (changed && pass < n - 1) {
        changed = false;
        pass++;
        #pragma omp parallel for
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] + w < dist[v]) {
                #pragma omp atomic
                dist[v] = std::min(dist[v], dist[u] + w);
                changed = true;
            }
        }
    }
}