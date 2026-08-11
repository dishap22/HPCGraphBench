#include <vector>
#include <queue>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    std::vector<std::vector<std::pair<int, double>>> graph(n);

    // Build the graph
    for (int i = 0; i < m; i++) {
        graph[src[i]].push_back({dst[i], weight[i]});
    }

    // Initialize the distance to the source to 0
    dist[source] = 0.0;

    // Perform the shortest path algorithm
    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n; i++) {
        int u = -1;
        double min_dist = INFINITY;

        // Find the unvisited node with the smallest distance
        for (int j = 0; j < n; j++) {
            if (dist[j] < min_dist && dist[j] != INFINITY) {
                min_dist = dist[j];
                u = j;
            }
        }

        // If no unvisited node is found, break the loop
        if (u == -1) break;

        // Update the distances to the neighboring nodes
        for (auto& neighbor : graph[u]) {
            double alt = dist[u] + neighbor.second;
            if (alt < dist[neighbor.first]) {
                dist[neighbor.first] = alt;
            }
        }

        // Mark the node as visited
        dist[u] = INFINITY;
    }
}