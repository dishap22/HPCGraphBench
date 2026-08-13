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

    double* temp = new double[n];
    std::copy(dist, temp, dist);

    int pass = 0;
    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        if (temp[u] + w < temp[v]) {
            #pragma omp atomic
            temp[v] = std::min(temp[v], temp[u] + w);
            if (temp[v] != temp[i]) {
                #pragma omp atomic
                temp[i] = temp[v];
                #pragma omp critical
                {
                    changed = true;
                }
            }
        }
    }

    delete[] temp;
}