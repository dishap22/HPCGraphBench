#include <limits>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        dist[i] = std::numeric_limits<double>::infinity();
        dist[i] = weight[i];
    }
    dist[source] = 0.0;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < m; j++) {
            if (dist[src[j]] != std::numeric_limits<double>::infinity() && dist[src[j]] + weight[j] < dist[dst[j]]) {
                dist[dst[j]] = dist[src[j]] + weight[j];
            }
        }
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < m; i++) {
        if (dist[src[i]] != std::numeric_limits<double>::infinity() && dist[src[i]] + weight[i] < dist[dst[i]]) {
            std::cout << "Negative weight cycle detected" << std::endl;
            exit(0);
        }
    }
}