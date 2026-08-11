#include <omp.h>
#include <vector>

using namespace std;

// Function to perform parallel Single Source Shortest Paths (SSSP)
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = numeric_limits<double>::infinity();
    }
    dist[source] = 0.0;

    // Iterate over each edge multiple times
    while (true) {
        bool changed = false;
        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Relax the edge (u, v, w)
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // Check for convergence
        bool converged = true;
        for (int i = 0; i < n && converged; ++i) {
            if (dist[i] == numeric_limits<double>::infinity()) {
                converged = false;
            }
        }

        if (!changed || !converged) break;
    }
}

// Example usage