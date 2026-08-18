#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int MAX_DISTANCE = numeric_limits<double>::max();

    // Initialize distances to infinity except for the source node
    for (int i = 0; i < n; ++i) {
        dist[i] = MAX_DISTANCE;
    }
    dist[source] = 0;

    // Relax edges multiple times
    for (int iter = 0; iter < n - 1; ++iter) {
        bool changed = false;
        #pragma omp parallel for reduction(min : dist)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double weight = weight[j];

            if (dist[u] != MAX_DISTANCE && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                changed = true;
            }
        }

        // Check if any distance has changed
        bool converged = true;
        for (int i = 0; i < n; ++i) {
            if (dist[i] == MAX_DISTANCE || dist[i] > dist[source]) {
                converged = false;
                break;
            }
        }

        if (!changed || !converged) {
            break;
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
