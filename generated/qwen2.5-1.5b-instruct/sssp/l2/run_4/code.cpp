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

    // Iterate over each edge and relax it
    for (int pass = 0; pass < n - 1 || dist[dst[pass]] != numeric_limits<double>::infinity(); ++pass) {
        #pragma omp parallel for reduction(min : dist)
        for (int i = 0; i < m; ++i) {
            if (weight[i] > 0 && dist[src[i]] + weight[i] < dist[dst[i]]) {
                dist[dst[i]] = dist[src[i]] + weight[i];
            }
        }

        // Check for convergence
        bool converged = true;
        for (int i = 0; i < n; ++i) {
            if (dist[i] == numeric_limits<double>::infinity()) {
                converged = false;
                break;
            }
        }
        if (converged) {
            return;
        }
    }
}