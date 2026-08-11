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