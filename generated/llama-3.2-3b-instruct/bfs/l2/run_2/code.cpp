#include <iostream>
#include <vector>
#include <queue>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier;
    std::vector<bool> visited(n, false);
    std::vector<int> next_frontier;

    // Initialize the current frontier with the source vertex
    frontier.push_back(source);
    visited[source] = true;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (visited[i]) continue;

        // Add all unvisited neighbours of the current frontier to the next frontier
        int offset = row_offsets[i];
        for (int j = offset; j < row_offsets[i + 1]; j++) {
            int neighbour = col_indices[j];
            if (!visited[neighbour]) {
                frontier.push_back(neighbour);
                visited[neighbour] = true;
            }
        }
    }

    #pragma omp barrier

    // Process the current frontier
    for (int v : frontier) {
        #pragma omp parallel for
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                dist[neighbour] = dist[v] + 1;
                visited[neighbour] = true;
            }
        }
    }

    #pragma omp barrier

    // Advance the next frontier
    while (!frontier.empty()) {
        int v = frontier.front();
        frontier.erase(frontier.begin());
        #pragma omp parallel for
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                frontier.push_back(neighbour);
                visited[neighbour] = true;
            }
        }
    }
}