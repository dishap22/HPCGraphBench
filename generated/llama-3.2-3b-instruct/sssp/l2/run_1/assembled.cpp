#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>
#include <numeric>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    std::fill(dist, dist + n, INFINITY);
    dist[source] = 0.0;

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.emplace_back(src[i], dst[i], weight[i]);
    }

    // Define a function to relax an edge
    auto relaxEdge = [&](int u, int v, double w) {
        if (dist[u] + w < dist[v]) {
            std::atomic_update(dist[v], dist[u] + w);
        }
    };

    // Create a vector of threads
    std::vector<std::thread> threads;
    for (const auto& edge : edges) {
        threads.emplace_back(relaxEdge, std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
    }

    // Wait for all threads to finish
    std::vector<std::atomic<bool>> done(n, false);
    for (auto& t : threads) {
        t.join();
        for (int i = 0; i < n; i++) {
            if (dist[i] != INFINITY) {
                done[i] = true;
            }
        }
    }

    // Check for convergence
    bool converged = true;
    for (const auto& d : dist) {
        if (d != INFINITY) {
            converged = false;
            break;
        }
    }

    // Repeat until convergence or n-1 passes
    int passes = 0;
    while (!converged && passes < n - 1) {
        // Reset done vector
        std::fill(done.begin(), done.end(), false);

        // Relax edges in parallel
        std::vector<std::thread> newThreads;
        for (const auto& edge : edges) {
            newThreads.emplace_back(relaxEdge, std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
        }

        // Wait for all threads to finish
        for (auto& t : newThreads) {
            t.join();
            for (int i = 0; i < n; i++) {
                if (dist[i] != INFINITY) {
                    done[i] = true;
                }
            }
        }

        // Check for convergence
        converged = true;
        for (const auto& d : dist) {
            if (d != INFINITY) {
                converged = false;
                break;
            }
        }

        passes++;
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
