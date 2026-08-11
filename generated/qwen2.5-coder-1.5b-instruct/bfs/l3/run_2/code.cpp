#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> queue;

    // Initialize distances and mark source node as visited
    dist[source] = 0;
    visited[source] = true;
    queue.push_back(source);

    while (!queue.empty()) {
        int u = queue.front();
        queue.erase(queue.begin());

        // Explore neighbors
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            int v = col_indices[i];
            if (!visited[v]) {
                dist[v] = dist[u] + 1;
                visited[v] = true;
                queue.push_back(v);
            }
        }
    }
}