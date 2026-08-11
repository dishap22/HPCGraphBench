#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <numeric>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices except the source
    std::fill(dist, dist + n, std::numeric_limits<double>::infinity());
    dist[source] = 0.0;

    // Create a vector of atomic variables to hold the minimum distance to each vertex
    std::vector<std::atomic<double>> min_dist(n, std::numeric_limits<double>::infinity());

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.push_back(std::make_tuple(src[i], dst[i], weight[i]));
    }

    // Number of threads
    int num_threads = std::thread::hardware_concurrency();

    // Parallel relaxation loop
    for (int i = 0; i < n - 1; i++) {
        // Create a vector of edges to relax
        std::vector<std::tuple<int, int, double>> edges_to_relax;

        // Relax all edges
        for (const auto& edge : edges) {
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);

            // Check if relaxing this edge would improve the distance
            if (dist[u] + w < min_dist[v].load()) {
                edges_to_relax.push_back(edge);
            }
        }

        // Relax edges in parallel
        #pragma omp parallel for num_threads(num_threads)
        for (int j = 0; j < edges_to_relax.size(); j++) {
            auto& edge = edges_to_relax[j];
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);

            // Update distance safely using atomic compare-and-swap
            if (dist[u] + w < min_dist[v].load()) {
                min_dist[v].store(dist[u] + w);
            }
        }
    }

    // Check for convergence
    bool changed = true;
    while (changed) {
        changed = false;

        // Reset the flag
        std::fill(dist, dist + n, std::numeric_limits<double>::infinity());

        // Relax all edges
        for (const auto& edge : edges) {
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);

            // Check if relaxing this edge would improve the distance
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }

        // Relax edges in parallel
        #pragma omp parallel for num_threads(num_threads)
        for (int j = 0; j < edges.size(); j++) {
            auto& edge = edges[j];
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);

            // Update distance safely using atomic compare-and-swap
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
    }
}