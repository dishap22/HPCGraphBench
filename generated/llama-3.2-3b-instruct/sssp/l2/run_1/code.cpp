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