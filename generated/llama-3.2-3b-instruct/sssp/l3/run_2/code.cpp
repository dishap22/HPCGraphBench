#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    double* temp_dist = new double[n];
    std::copy(dist, temp_dist, dist);

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        #pragma omp critical
        {
            if (dist[u] + w < temp_dist[v]) {
                temp_dist[v] = std::min(temp_dist[v], dist[u] + w);
                if (temp_dist[v] != dist[v]) {
                    dist[v] = temp_dist[v];
                    #pragma omp atomic
                    changed = true;
                }
            }
        }
    }

    delete[] temp_dist;

    int pass = 0;
    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            #pragma omp critical
            {
                if (dist[u] + w < temp_dist[v]) {
                    temp_dist[v] = std::min(temp_dist[v], dist[u] + w);
                    if (temp_dist[v] != dist[v]) {
                        dist[v] = temp_dist[v];
                        #pragma omp atomic
                        changed = true;
                    }
                }
            }
        }
        pass++;
    }
}