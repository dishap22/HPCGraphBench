#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::queue<int> q;
    std::vector<bool> visited(n, false);
    std::vector<int> parent(n, -1);

    q.push(source);
    visited[source] = true;
    dist[source] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
            int v = col_indices[i];
            if (!visited[v]) {
                q.push(v);
                visited[v] = true;
                dist[v] = dist[u] + 1;
                parent[v] = u;
            }
        }
    }
}