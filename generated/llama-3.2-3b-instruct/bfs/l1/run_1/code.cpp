#include <iostream>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Create a queue and enqueue the source vertex
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int u = queue[i % n];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                queue.push_back(v);
                dist[v] = dist[u] + 1;
            }
        }
    }
}