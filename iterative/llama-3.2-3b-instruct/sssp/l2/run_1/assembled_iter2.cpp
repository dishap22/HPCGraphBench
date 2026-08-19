#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <atomic>
#include <thread>

#define INFINITY 1e100

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    std::vector<std::vector<std::pair<int, int>>> edges(n);
    for (int i = 0; i < m; i++) {
        edges[src[i]].push_back({dst[i], weight[i]});
    }

    std::atomic<double> dist_copy(dist, std::memory_order_relaxed);

    auto relax = [&](int u) {
        for (const auto& edge : edges[u]) {
            int v = edge.first;
            double w = edge.second;
            if (dist_copy.load(std::memory_order_relaxed) + w < dist_copy.load(std::memory_order_relaxed)) {
                dist_copy.store(dist_copy.load(std::memory_order_relaxed) + w, std::memory_order_relaxed);
            }
        }
    };

    int num_threads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    for (int i = 0; i < n; i++) {
        threads.emplace_back(relax, i);
    }
    for (auto& t : threads) {
        t.join();
    }

    for (int i = 0; i < n; i++) {
        if (dist_copy.load(std::memory_order_relaxed) != INFINITY) {
            for (int j = 0; j < n; j++) {
                if (dist_copy.load(std::memory_order_relaxed) + weight[j * n + i] < dist_copy.load(std::memory_order_relaxed)) {
                    dist_copy.store(dist_copy.load(std::memory_order_relaxed) + weight[j * n + i], std::memory_order_relaxed);
                }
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
