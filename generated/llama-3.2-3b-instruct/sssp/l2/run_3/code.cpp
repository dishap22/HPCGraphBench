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
    std::vector<std::atomic<double>> atomicDist(n, 0.0);

    // Create a vector of threads to hold the edges to relax
    std::vector<std::vector<std::pair<int, int>>> edges(m);

    // Populate the edges vector
    for (int i = 0; i < m; i++) {
        edges[i].push_back({src[i], dst[i]});
    }

    // Define a function to relax an edge
    auto relaxEdge = [&](int u, int v, double w) {
        if (dist[u] + w < atomicDist[v].load()) {
            atomicDist[v].store(dist[u] + w);
        }
    };

    // Parallelize the relaxation of edges
    std::vector<std::thread> threads;
    for (auto& edge : edges) {
        threads.emplace_back(relaxEdge, edge.first, edge.second, weight);
    }
    for (auto& thread : threads) {
        thread.join();
    }

    // Repeat relaxation until no distance changes
    int maxIterations = n - 1;
    for (int i = 0; i < maxIterations; i++) {
        bool distanceChanged = false;
        for (auto& edge : edges) {
            relaxEdge(edge.first, edge.second, weight[edge.size() - 1]);
            if (atomicDist[edge.first].load() != dist[edge.first]) {
                distanceChanged = true;
            }
        }
        if (!distanceChanged) {
            break;
        }
    }
}