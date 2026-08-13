#include <omp.h>
#include <vector>

using namespace std;

// Function to perform parallel Single Source Shortest Path (SSSP)
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = numeric_limits<double>::infinity();
    }
    dist[source] = 0.0;

    // Iterate through each edge and relax it
    for (int k = 0; k < n - 1; ++k) {
        #pragma omp parallel for reduction(min : dist[dst])
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] != numeric_limits<double>::infinity() && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
}

// Example usage