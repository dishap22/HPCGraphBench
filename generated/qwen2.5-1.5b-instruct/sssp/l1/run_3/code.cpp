#include <omp.h>
#include <iostream>

// Function to implement the Bellman-Ford algorithm in parallel
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    #pragma omp parallel for default(none) shared(n, m, src, dst, weight, source, dist)
    for (int i = 0; i < n; ++i) {
        dist[i] = std::numeric_limits<double>::infinity();
        dist[source] = 0;
    }

    // Relaxation loop
    for (int k = 1; k <= n - 1; ++k) {
        for (int i = 0; i < m; ++i) {
            if (src[i] != -1 && dist[src[i]] + weight[i] < dist[dst[i]]) {
                dist[dst[i]] = dist[src[i]] + weight[i];
            }
        }
    }

    // Check for negative cycles
    for (int i = 0; i < m; ++i) {
        if (src[i] != -1 && dist[src[i]] + weight[i] < dist[dst[i]]) {
            std::cout << "Negative cycle detected!" << std::endl;
            return;
        }
    }
}

// Dummy data points for testing
const int N = 5;
const int M = 6;