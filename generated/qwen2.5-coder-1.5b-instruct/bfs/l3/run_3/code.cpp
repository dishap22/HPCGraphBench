#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, 0); // Track visited vertices
    std::queue<int> q; // Queue for BFS

    // Initialize distances and enqueue source
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;
    q.push(source);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        // Mark u as visited
        visited[u] = 1;

        // Process neighbors
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            int v = col_indices[i];
            if (visited[v] == 0 && dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}