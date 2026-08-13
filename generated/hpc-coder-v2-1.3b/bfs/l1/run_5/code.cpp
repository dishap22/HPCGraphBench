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

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (visited[i]) {
            for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
                int neighbor = col_indices[j];
                if (!visited[neighbor]) {
                    q.push(neighbor);
                    visited[neighbor] = true;
                    parent[neighbor] = i;
                    dist[neighbor] = dist[i] + 1;
                }
            }
        }
    }
}