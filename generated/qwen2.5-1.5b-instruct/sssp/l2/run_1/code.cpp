#include <omp.h>
#include <vector>

using namespace std;

// Function to perform parallel Single Source Shortest Paths (SSSP)
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances with infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = INT_MAX;
        dist[source] = 0;
    }

    // Iterate over each edge multiple times
    while (true) {
        bool changed = false;

        #pragma omp parallel for reduction(+:changed)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            // Relax the edge (u, v, w)
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }

        // Check for convergence
        bool converged = true;
        for (int i = 0; i < n; ++i) {
            if (dist[i] == INT_MAX || dist[i] > dist[0]) {
                converged = false;
                break;
            }
        }

        if (!changed || !converged) {
            break;
        }
    }
}