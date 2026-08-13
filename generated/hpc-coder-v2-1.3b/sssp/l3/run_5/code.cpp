#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>

using namespace std;

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        dist[i] = numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    bool changed = true;
    int pass = 0;
    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];
            if (dist[u] + w < dist[v]) {
                #pragma omp atomic
                dist[v] = min(dist[v], dist[u] + w);
                changed = true;
            }
        }
        pass++;
    }
}