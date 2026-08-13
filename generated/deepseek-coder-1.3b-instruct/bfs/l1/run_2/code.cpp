#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, 0);
    std::queue<int> q;

    dist[source] = 0;
    visited[source] = 1;
    q.push(source);

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n; i++) {
        int node = q.front();
        q.pop();

        for (int j = row_offsets[node]; j < row_offsets[node + 1]; j++) {
            int neighbor = col_indices[j];

            if (!visited[neighbor]) {
                dist[neighbor] = dist[node] + 1;
                visited[neighbor] = 1;
                q.push(neighbor);
            }
        }
    }
}