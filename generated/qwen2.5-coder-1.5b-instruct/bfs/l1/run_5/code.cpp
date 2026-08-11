#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> queue;
    queue.push_back(source);
    visited[source] = true;

    while (!queue.empty()) {
        int current = queue.front();
        queue.erase(queue.begin());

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