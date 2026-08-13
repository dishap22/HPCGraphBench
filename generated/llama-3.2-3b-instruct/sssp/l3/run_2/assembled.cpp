#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0;

    double* temp_dist = new double[n];
    std::copy(dist, temp_dist, dist);

    #pragma omp parallel for
    for (int i = 0; i < m; i++) {
        int u = src[i];
        int v = dst[i];
        double w = weight[i];

        #pragma omp critical
        {
            if (dist[u] + w < temp_dist[v]) {
                temp_dist[v] = std::min(temp_dist[v], dist[u] + w);
                if (temp_dist[v] != dist[v]) {
                    dist[v] = temp_dist[v];
                    #pragma omp atomic
                    changed = true;
                }
            }
        }
    }

    delete[] temp_dist;

    int pass = 0;
    while (changed && pass < n - 1) {
        changed = false;
        #pragma omp parallel for
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            #pragma omp critical
            {
                if (dist[u] + w < temp_dist[v]) {
                    temp_dist[v] = std::min(temp_dist[v], dist[u] + w);
                    if (temp_dist[v] != dist[v]) {
                        dist[v] = temp_dist[v];
                        #pragma omp atomic
                        changed = true;
                    }
                }
            }
        }
        pass++;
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
