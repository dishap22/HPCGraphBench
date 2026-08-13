#include <omp.h>
#include <vector>

using namespace std;

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int MAX_INF = 1e9; // Maximum possible value for infinity

    #pragma omp parallel for reduction(+:dist)
    for (int v = 0; v < n; ++v) {
        if (src[v] == -1) { // Unreachable vertex
            dist[v] = MAX_INF;
        } else {
            dist[v] = weight[src[v]];
        }
    }

    for (int iter = 0; iter < n-1; ++iter) {
        #pragma omp parallel for reduction(min:dist)
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                if (dst[u] != -1 && dist[u] + weight[dst[u]] < dist[v]) {
                    dist[v] = dist[u] + weight[dst[u]];
                }
            }
        }
    }
}