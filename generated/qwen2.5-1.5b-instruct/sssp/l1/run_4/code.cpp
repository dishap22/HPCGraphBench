#include <omp.h>
#include <vector>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int MAX_INF = 1e9;

    // Initialize distances with infinity except for the source node
    for (int i = 0; i < n; ++i) {
        if (i == source) {
            dist[i] = 0;
        } else {
            dist[i] = MAX_INF;
        }
    }

    // Relax all edges |E| times
    for (int k = 0; k < n - 1; ++k) {
        #pragma omp parallel for reduction(+:dist)
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (src[j] != i && dist[src[j]] != MAX_INF && dist[src[j]] + weight[j] < dist[i]) {
                    dist[i] = dist[src[j]] + weight[j];
                }
            }
        }
    }
}