#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <cmath>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    for (int i = 0; i < n; i++) {
        dist[i] = INFINITY;
    }
    dist[source] = 0.0;

    // Define the number of threads
    int num_threads = std::thread::hardware_concurrency();

    // Create a vector to store the edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.push_back(std::make_tuple(src[i], dst[i], weight[i]));
    }

    // Define a function to relax an edge
    auto relax_edge = [&](auto& edges, int u, int v, double w) {
        if (dist[u] + w < dist[v]) {
            std::atomic_for_each([&](auto& e) {
                if (e.first == v) {
                    e.second = std::min(e.second, dist[u] + w);
                }
            }, edges);
            dist[v] = std::min(dist[v], dist[u] + w);
        }
    };

    // Parallel relaxation
    for (int i = 0; i < n - 1; i++) {
        std::vector<std::thread> threads;
        for (auto& edge : edges) {
            threads.emplace_back(relax_edge, std::ref(edges), std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
        }
        for (auto& thread : threads) {
            thread.join();
        }
    }

    // Check for negative-weight cycles
    for (auto& edge : edges) {
        relax_edge(edges, std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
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
