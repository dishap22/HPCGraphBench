#include <iostream>
#include <vector>
#include <queue>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<std::vector<int>> frontier;
    std::vector<bool> visited(n, false);
    std::vector<int> next_frontier;

    // Initialize the frontier with the source vertex
    frontier.push_back({source});
    visited[source] = true;

    while (!frontier.empty()) {
        // Create a lock to protect access to the frontier and next_frontier
        std::lock_guard<std::mutex> lock(mutex);

        // Advance the current frontier
        std::vector<int> current_frontier = frontier;
        frontier.clear();

        // Process each vertex in the current frontier
        for (int vertex : current_frontier) {
            // Get the range of indices for the current vertex
            int start = row_offsets[vertex];
            int end = row_offsets[vertex + 1];

            // Explore each neighbour of the current vertex
            for (int i = start; i < end; ++i) {
                int neighbour = col_indices[i];

                // If the neighbour has not been visited, add it to the frontier and mark it as visited
                if (!visited[neighbour]) {
                    frontier.push_back(neighbour);
                    visited[neighbour] = true;
                    dist[neighbour] = dist[vertex] + 1;
                }
            }
        }

        // Advance to the next frontier
        next_frontier.swap(frontier);
    }
}