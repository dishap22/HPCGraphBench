#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <atomic>
#include <limits>

#define INFINITY std::numeric_limits<double>::infinity()

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    std::vector<std::vector<std::pair<int, int>>> graph(n);
    for (int i = 0; i < m; ++i) {
        graph[src[i]].emplace_back(dst[i], weight[i]);
    }

    for (int _ = 0; _ < n - 1; ++_) {
        std::vector<std::atomic<double>> dist_copy(n, INFINITY);
        std::vector<bool> updated(n, false);
        for (int i = 0; i < n; ++i) {
            dist_copy[i] = dist[i];
        }

        #pragma omp parallel for
        for (int i = 0; i < n; ++i) {
            for (const auto& edge : graph[i]) {
                const int u = edge.first;
                const int v = edge.second;
                const double weight = edge.third;
                if (dist_copy[u] + weight < dist_copy[v]) {
                    dist_copy[v] = dist_copy[u] + weight;
                    updated[v] = true;
                }
            }
        }

        if (std::equal(dist_copy.begin(), dist_copy.end(), dist.begin(), [](double a, double b) {
            return a == b;
        })) {
            break;
        }

        dist = dist_copy.data();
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
