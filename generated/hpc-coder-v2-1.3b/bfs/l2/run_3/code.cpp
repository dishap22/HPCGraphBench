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

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        #pragma omp parallel for
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                q.push(neighbour);
                dist[neighbour] = dist[current] + 1;
                visited[neighbour] = true;
            }
        }
    }
}