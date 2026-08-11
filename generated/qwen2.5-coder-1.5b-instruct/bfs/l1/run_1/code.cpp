#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> queue(n);

    // Mark the source node as visited and enqueue it
    visited[source] = true;
    queue[0] = source;

    int front = 0, rear = 0;

    while (front <= rear) {
        int u = queue[front++];
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            int v = col_indices[i];
            if (!visited[v]) {
                visited[v] = true;
                queue[++rear] = v;
                dist[v] = dist[u] + 1;
            }
        }
    }
}