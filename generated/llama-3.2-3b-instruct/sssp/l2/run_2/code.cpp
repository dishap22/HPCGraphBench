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

    // Create a vector of atomic variables to hold the minimum distance for each vertex
    std::vector<std::atomic<double>> min_dist(n, 0.0);

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.push_back(std::make_tuple(src[i], dst[i], weight[i]));
    }

    // Parallel relaxation
    #pragma omp parallel for
    for (int _ = 0; _ < n - 1; _++) {
        bool changed = false;
        #pragma omp parallel for
        for (auto& edge : edges) {
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);
            double new_dist = dist[u] + w;
            if (new_dist < min_dist[v].load()) {
                min_dist[v].store(new_dist);
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }

    // Check for negative-weight cycles
    for (auto& edge : edges) {
        int u = std::get<0>(edge);
        int v = std::get<1>(edge);
        double w = std::get<2>(edge);
        if (dist[u] + w < min_dist[v].load()) {
            std::cerr << "Negative-weight cycle detected" << std::endl;
            exit(1);
        }
    }
}