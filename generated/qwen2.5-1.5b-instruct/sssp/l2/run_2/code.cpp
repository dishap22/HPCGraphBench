#include <omp.h>
#include <algorithm>

// Function to perform parallel Single Source Shortest Paths (SSSP)
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = std::numeric_limits<double>::infinity();
    }
    dist[source] = 0;

    // Iterate through each edge and relax it
    while (true) {
        bool changed = false;
        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] != std::numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // Check for convergence
        bool converged = true;
        for (int i = 0; i < n; ++i) {
            if (dist[i] == std::numeric_limits<double>::infinity()) {
                converged = false;
                break;
            }
        }

        if (!changed || !converged) {
            break;
        }
    }
}