#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> next_frontier;
    std::vector<int> current_frontier;

    // Initialize the source node
    visited[source] = true;
    current_frontier.push_back(source);

    while (!current_frontier.empty()) {
        next_frontier.clear();

        #pragma omp parallel for
        for (int i : current_frontier) {
            for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
                int neighbor = col_indices[j];
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    next_frontier.push_back(neighbor);
                }
            }
        }

        // Barrier to ensure all threads have completed processing the current frontier before advancing to the next level
        #pragma omp barrier

        current_frontier.swap(next_frontier);
    }
}