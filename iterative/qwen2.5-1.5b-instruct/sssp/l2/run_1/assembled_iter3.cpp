#include <omp.h>
#include <vector>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const int max_passes = n - 1;
    for (int passes = 0; passes <= max_passes; ++passes) {
        bool has_changes = false;
        #pragma omp parallel for num_threads(n)
        for (int i = 0; i < m; ++i) {
            if (src[i] != -1 && dst[i] != -1 && weight[i] > 0) {
                double new_dist = dist[src[i]] + weight[i];
                if (new_dist < dist[dst[i]]) {
                    dist[dst[i]] = new_dist;
                    has_changes = true;
                }
            }
        }
        // Check for convergence
        bool converged = true;
        for (int i = 0; i < m; ++i) {
            if (src[i] != -1 && dst[i] != -1 && weight[i] > 0) {
                if (dist[src[i]] + weight[i] < dist[dst[i]]) {
                    converged = false;
                    break;
                }
            }
        }
        if (!has_changes || !converged) {
            return;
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
