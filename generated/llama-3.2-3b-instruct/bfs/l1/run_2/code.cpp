#include <iostream>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, 0);
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1) {
            for (int j = row_offsets[i]; row_offsets[i + 1] - row_offsets[i] != 0; j = col_indices[dist[i]]) {
                int neighbor = col_indices[j];
                if (visited[neighbor] == 0) {
                    visited[neighbor] = 1;
                    queue.push_back(neighbor);
                    dist[neighbor] = dist[i] + 1;
                }
            }
        }
    }

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (dist[i] == -1) {
            dist[i] = -1;
        }
    }
}