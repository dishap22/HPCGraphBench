#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue(n); // Queue for BFS
    std::vector<bool> visited(n, false); // Array to keep track of visited vertices

    // Mark the source as visited and enqueue it
    visited[source] = true;
    queue[0] = source;

    while (!queue.empty()) {
        int current = queue.front();
        queue.erase(queue.begin());

        // Update the distance of all adjacent vertices
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; ++i) {
            int neighbor = col_indices[i];
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                queue.push_back(neighbor);
                dist[neighbor] = dist[current] + 1;
            }
        }
    }
}