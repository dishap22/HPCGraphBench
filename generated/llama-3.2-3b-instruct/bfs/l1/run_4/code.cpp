#include <iostream>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, 0);
    std::vector<int> queue;

    // Initialize the distance array with -1
    std::fill(dist, dist + n, -1);

    // Enqueue the source vertex
    queue.push_back(source);
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int u = queue[i % n];
        visited[u] = 1;

        #pragma omp for schedule(static)
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (!visited[v]) {
                queue.push_back(v);
                dist[v] = dist[u] + 1;
            }
        }
    }
}