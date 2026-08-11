#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source vertex
    for (int i = 0; i < n; ++i) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    // Iterate through the graph multiple times
    #pragma omp parallel for reduction(min:dist[])
    for (int k = 0; k < n; ++k) {
        // Update distances for vertices adjacent to the current vertex
        for (int i = 0; i < m; ++i) {
            if (dist[src[i]] != std::numeric_limits<double>::infinity() && dist[src[i]] + weight[i] < dist[dst[i]]) {
                dist[dst[i]] = dist[src[i]] + weight[i];
            }
        }
    }
}