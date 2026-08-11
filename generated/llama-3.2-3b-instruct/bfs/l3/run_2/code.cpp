#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Create a queue and enqueue the source node
    std::queue<int> queue;
    queue.push(source);

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int u = queue.front();
        queue.pop();

        #pragma omp for schedule(static)
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue.push(v);
            }
        }
    }
}