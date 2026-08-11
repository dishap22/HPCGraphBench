#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, 0);
    std::queue<int> q;
    q.push(source);
    visited[source] = 1;
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (visited[i] == 0) {
            dist[i] = -1;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            if (visited[col_indices[v]] == 0) {
                q.push(col_indices[v]);
                visited[col_indices[v]] = 1;
                dist[col_indices[v]] = dist[u] + 1;
            }
        }
    }
}