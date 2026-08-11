#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    std::fill(dist, dist + n, std::numeric_limits<double>::infinity());

    // Set the distance to the source vertex to 0
    dist[source] = 0.0;

    // Number of iterations
    int max_iterations = n - 1;

    // Number of threads
    int num_threads = std::thread::hardware_concurrency();

    // Create a vector to store the edges
    std::vector<std::tuple<int, int, double>> edges;

    // Populate the edges vector
    for (int i = 0; i < m; i++) {
        edges.push_back(std::make_tuple(src[i], dst[i], weight[i]));
    }

    // Parallel relaxation
    #pragma omp parallel for num_threads(num_threads)
    for (int _ = 0; _ < max_iterations; _++) {
        #pragma omp task
        for (auto& edge : edges) {
            int u = std::get<0>(edge);
            int v = std::get<1>(edge);
            double w = std::get<2>(edge);

            // Check if the edge relaxes the distance
            if (dist[u] + w < dist[v]) {
                // Use atomic compare-and-swap to update the distance
                if (std::atomic_compare_exchange_weak(dist + v, &dist[v], dist[u] + w)) {
                    // If the update was successful, continue to the next edge
                    continue;
                }
            }
        }
    }
}