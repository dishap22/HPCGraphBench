#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    // Create a vector of atomic variables to hold the minimum distance for each vertex
    std::vector<std::atomic<double>> min_dist(n, 0.0);

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.emplace_back(src[i], dst[i], weight[i]);
    }

    // Number of threads
    int num_threads = std::thread::hardware_concurrency();

    // Create a vector to hold the threads
    std::vector<std::thread> threads;

    // Function to relax edges in parallel
    auto relax_edges = [&](int start, int end) {
        for (int i = start; i < end; i++) {
            auto [u, v, w] = edges[i];
            if (dist[u] + w < min_dist[v]) {
                min_dist[v] = dist[u] + w;
            }
        }
    };

    // Create and start threads
    for (int i = 0; i < num_threads; i++) {
        int start = i * (m / num_threads);
        int end = (i == num_threads - 1) ? m : (i + 1) * (m / num_threads);
        threads.emplace_back(relax_edges, start, end);
    }

    // Wait for all threads to finish
    for (auto& thread : threads) {
        thread.join();
    }

    // Check for convergence
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < m; i++) {
            auto [u, v, w] = edges[i];
            if (dist[u] + w < min_dist[v]) {
                min_dist[v] = dist[u] + w;
                changed = true;
            }
        }
    }

    // Print the shortest distances
    for (int i = 0; i < n; i++) {
        std::cout << "Shortest distance from " << source << " to " << i << ": " << min_dist[i] << std::endl;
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
