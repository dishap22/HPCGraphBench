#include <omp.h>
#include <limits>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int max_passes = 100;
    bool converged = false;

    while (!converged && max_passes > 0) {
        max_passes--;
        dist[source] = 0.0; // Distance to source is always zero

        #pragma omp parallel for reduction(min : dist)
        for (int i = 0; i < n; ++i) {
            if (src[i] == -1 || dst[i] == -1) continue; // Skip unreachable nodes

            double min_weight = std::numeric_limits<double>::infinity();

            for (int j = 0; j < m; ++j) {
                if (dst[j] == i) { // Relaxation step
                    double weight = weight[j];

                    if (weight >= 0 && dist[src[j]] != std::numeric_limits<double>::infinity() && dist[src[j]] + weight < dist[i]) {
                        dist[i] = dist[src[j]] + weight;
                    }
                }
            }

            // Update minimum weight
            if (min_weight != dist[i]) {
                dist[i] = min_weight;
                converged = true;
            }
        }
    }

    // Ensure distances do not go negative
    for (int i = 0; i < n; ++i) {
        if (dist[i] < 0) dist[i] = std::numeric_limits<double>::infinity();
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
