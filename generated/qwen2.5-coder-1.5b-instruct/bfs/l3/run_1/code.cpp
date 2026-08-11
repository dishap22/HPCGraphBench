#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, false);
    std::queue<int> q;

    // Initialize distances and mark source node as visited
    dist[source] = 0;
    visited[source] = true;
    q.push(source);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        // Process neighbors of u
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            int v = col_indices[i];

            // If v has not been visited, update its distance and enqueue it
            if (!visited[v]) {
                dist[v] = dist[u] + 1;
                visited[v] = true;
                q.push(v);
            }
        }
    }
}