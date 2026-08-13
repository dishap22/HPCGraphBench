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