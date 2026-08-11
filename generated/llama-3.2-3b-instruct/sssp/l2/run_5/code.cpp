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