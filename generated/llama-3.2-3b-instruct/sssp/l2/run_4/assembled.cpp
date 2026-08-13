#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distance to infinity for all vertices
    std::fill(dist, dist + n, INFINITY);

    // Initialize distance to source vertex as 0
    dist[source] = 0.0;

    // Number of threads
    int num_threads = std::thread::hardware_concurrency();

    // Create a vector to store the edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.emplace_back(src[i], dst[i], weight[i]);
    }

    // Divide the edges into chunks for parallel processing
    int chunk_size = m / num_threads;
    std::vector<std::vector<std::tuple<int, int, double>>> chunks;
    for (int i = 0; i < num_threads; i++) {
        chunks.emplace_back();
    }
    for (int i = 0; i < m; i++) {
        chunks[i % num_threads].emplace_back(edges[i]);
    }

    // Parallel relaxation
    std::vector<std::atomic<double>> dist_copy(n, 0.0);
    for (int i = 0; i < n - 1; i++) {
        for (auto& chunk : chunks) {
            std::vector<std::tuple<int, int, double>> new_edges;
            for (auto& edge : chunk) {
                int u = std::get<0>(edge);
                int v = std::get<1>(edge);
                double w = std::get<2>(edge);
                if (dist_copy[u] + w < dist_copy[v]) {
                    new_edges.emplace_back(u, v, w);
                }
            }
            chunk = new_edges;
        }

        // Update distances in parallel
        std::vector<std::atomic<double>> temp_dist_copy(n, 0.0);
        std::vector<std::atomic<bool>> updated(n, false);
        for (auto& chunk : chunks) {
            for (auto& edge : chunk) {
                int u = std::get<0>(edge);
                int v = std::get<1>(edge);
                double w = std::get<2>(edge);
                if (dist_copy[u] + w < dist_copy[v]) {
                    temp_dist_copy[v] = std::min(temp_dist_copy[v], dist_copy[u] + w);
                    updated[v] = true;
                }
            }
        }

        // Update distances
        for (int j = 0; j < n; j++) {
            if (updated[j]) {
                dist_copy[j] = temp_dist_copy[j];
            }
        }
    }

    // Check for convergence
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            for (auto& edge : chunks[i % num_threads]) {
                int u = std::get<0>(edge);
                int v = std::get<1>(edge);
                double w = std::get<2>(edge);
                if (dist_copy[u] + w < dist_copy[v]) {
                    dist_copy[v] = dist_copy[u] + w;
                    changed = true;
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
