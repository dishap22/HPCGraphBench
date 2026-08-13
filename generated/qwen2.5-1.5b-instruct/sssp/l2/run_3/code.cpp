#include <omp.h>
#include <vector>

// Function to perform Parallel Single-Source Shortest Paths using Iterative Edge Relaxation
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    // Iterate over each edge multiple times
    while (true) {
        bool changed = false;
        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Relax the edge if it's possible and the new distance is better
            if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // Check if any distance has changed
        if (!changed) break;
    }
}

// Example usage