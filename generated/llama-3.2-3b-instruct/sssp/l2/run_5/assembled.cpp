#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.push_back(std::make_tuple(src[i], dst[i], weight[i]));
    }

    // Parallel relaxation
    int num_threads = std::thread::hardware_concurrency();
    std::vector<std::atomic<double>> dists(n, 0.0);
    std::vector<std::atomic<bool>> updated(n, false);

    auto relax = [&](int u) {
        for (auto [v, w] : edges) {
            if (v == u) continue;
            double new_dist = dist[u] + w;
            if (new_dist < dists[v]) {
                dists[v] = new_dist;
                updated[v] = true;
            }
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; i++) {
        threads.emplace_back(relax, i);
    }

    for (int i = 0; i < n - 1; i++) {
        std::fill(updated.begin(), updated.end(), false);

        for (int j = 0; j < num_threads; j++) {
            threads[j].join();
            for (int k = 0; k < n; k++) {
                if (updated[k]) {
                    relax(k);
                }
            }
        }
    }

    // Check for negative-weight cycles
    for (int i = 0; i < n; i++) {
        for (auto [v, w] : edges) {
            if (dist[i] + w < dist[v]) {
                std::cerr << "Negative-weight cycle detected" << std::endl;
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
