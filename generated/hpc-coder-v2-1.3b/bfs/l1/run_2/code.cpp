#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;
    visited[source] = true;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dist[i] = -1;
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        #pragma omp parallel for
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            if (!visited[col_indices[v]]) {
                q.push(col_indices[v]);
                visited[col_indices[v]] = true;
                dist[col_indices[v]] = dist[u] + 1;
            }
        }
    }
}