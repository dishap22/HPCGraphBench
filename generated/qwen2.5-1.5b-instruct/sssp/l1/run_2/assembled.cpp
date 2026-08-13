#include <omp.h>
#include <vector>

using namespace std;

// Function to initialize distances with infinity except for the source node
void initDistances(vector<double>& dist) {
    #pragma omp parallel for
    for (int i = 0; i < dist.size(); ++i) {
        if (i != source)
            dist[i] = numeric_limits<double>::infinity();
        else
            dist[i] = 0;
    }
}

// Parallelized version of Bellman-Ford algorithm
void bellmanFordParallel(int n, int m, const vector<int>& src, const vector<int>& dst, const vector<double>& weight, int source, vector<double>& dist) {
    // Initialize distances array
    initDistances(dist);

    // Relaxation loop
    for (int i = 1; i <= n - 1; ++i) {
        #pragma omp parallel for reduction(+:dist)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }

        // Check for negative-weight cycles
        bool hasNegativeCycle = false;
        #pragma omp parallel for reduction(+:hasNegativeCycle)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                hasNegativeCycle = true;
                break;
            }
        }

        if (hasNegativeCycle) {
            cout << "Graph contains a negative-weight cycle." << endl;
            return;
        }
    }

    // Final relaxation step
    #pragma omp parallel for reduction(+:dist)
    for (int j = 0; j < m; ++j) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];

        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
        }
    }
}

// ======================================================================
// DRIVER HARNESS (auto-generated — do not edit)
// ======================================================================

// ============================================================================
// SSSP Driver Harness
// ============================================================================
// This file is appended to the generated sssp() function to create a
// compilable program.  It reads an edge-list graph from stdin, calls sssp(),
// and prints the dist[] array to stdout.
//
// Input format (stdin):
//   n m source
//   src[0] dst[0] weight[0]
//   src[1] dst[1] weight[1]
//   ...
//
// Output format (stdout):
//   dist[0] dist[1] ... dist[n-1]
//   (each value is "%.6f" or "inf" for unreachable vertices)
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <limits>


int main() {
    int n, m, source;
    if (scanf("%d %d %d", &n, &m, &source) != 3) {
        fprintf(stderr, "ERROR: failed to read n, m, source\n");
        return 1;
    }

    std::vector<int> src_arr(m), dst_arr(m);
    std::vector<double> weight_arr(m);

    for (int i = 0; i < m; i++) {
        if (scanf("%d %d %lf", &src_arr[i], &dst_arr[i], &weight_arr[i]) != 3) {
            fprintf(stderr, "ERROR: failed to read edge %d\n", i);
            return 1;
        }
    }

    std::vector<double> dist(n, std::numeric_limits<double>::infinity());
    sssp(n, m, src_arr.data(), dst_arr.data(), weight_arr.data(), source, dist.data());

    for (int i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        if (std::isinf(dist[i])) {
            printf("inf");
        } else {
            printf("%.6f", dist[i]);
        }
    }
    printf("\n");

    return 0;
}
