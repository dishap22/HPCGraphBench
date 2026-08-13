#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    // Create a vector of atomic variables to hold the minimum distance for each vertex
    std::vector<std::atomic<double>> min_dist(n, 0.0);

    // Create a vector of threads to relax edges in parallel
    std::vector<std::thread> threads;

    // Relax edges in parallel
    for (int i = 0; i < n - 1; i++) {
        threads.clear();

        // Create a vector of edges to relax
        std::vector<std::tuple<int, int, double>> edges;
        for (int j = 0; j < m; j++) {
            edges.push_back(std::make_tuple(src[j], dst[j], weight[j]));
        }

        // Relax edges in parallel
        for (auto& edge : edges) {
            int u, v, w;
            std::tie(u, v, w) = edge;
            threads.emplace_back([&min_dist, &dist, &u, &v, &w]() {
                if (min_dist[u] + w < min_dist[v]) {
                    min_dist[v] = min_dist[u] + w;
                }
            });
        }

        // Wait for all threads to finish
        for (auto& thread : threads) {
            thread.join();
        }

        // Update min_dist with the results from all threads
        for (int j = 0; j < n; j++) {
            min_dist[j].store(dist[j]);
        }
    }

    // Check for negative-weight cycles
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u, v, w;
            std::tie(u, v, w) = edges[j];
            if (min_dist[u] + w < min_dist[v]) {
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
