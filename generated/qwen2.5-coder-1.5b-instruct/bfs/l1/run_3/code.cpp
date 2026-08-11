#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> queue;
    queue.push_back(source);
    visited[source] = true;

#pragma omp parallel for
    for (int i = 0; i < queue.size(); ++i) {
        int u = queue[i];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
            int v = col_indices[j];
            if (!visited[v]) {
                visited[v] = true;
                queue.push_back(v);
                dist[v] = dist[u] + 1;
            }
        }
    }
}