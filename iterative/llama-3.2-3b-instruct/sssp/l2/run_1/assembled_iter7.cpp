#include <vector>
#include <algorithm>
#include <atomic>
#include <iostream>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize the distance array with INFINITY for all vertices
    std::vector<std::atomic<double>> dist_copy(n, std::numeric_limits<double>::infinity());
    for (int i = 0; i < n; i++) {
        dist_copy[i] = dist[i];
    }

    // Relax all edges m times
    for (int i = 0; i < n - 1; i++) {
        #pragma omp parallel for num_threads(n)
        for (int j = 0; j < m; j++) {
            int u = src[j], v = dst[j];
            double w = weight[j];
            #pragma omp critical
            {
                if (dist_copy[u] + w < dist_copy[v]) {
                    dist_copy[v] = dist_copy[u] + w;
                }
            }
        }
    }

    // Check for negative-weight cycles
    for (int j = 0; j < m; j++) {
        int u = src[j], v = dst[j];
        double w = weight[j];
        #pragma omp critical
        {
            if (dist_copy[u] + w < dist_copy[v]) {
                std::cout << "Negative-weight cycle detected" << std::endl;
                return;
            }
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
