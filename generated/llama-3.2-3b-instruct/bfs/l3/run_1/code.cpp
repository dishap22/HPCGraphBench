#include <iostream>
#include <vector>
#include <queue>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Create a queue and enqueue the source node
    std::queue<int> queue;
    queue.push(source);

    // Mark the source node as visited
    dist[source] = 0;

    #pragma omp parallel for
    for (int u = 0; u <= n; u++) {
        while (!queue.empty()) {
            int u = queue.front();
            queue.pop();

            #pragma omp for schedule(static)
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                int v = col_indices[i];
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    queue.push(v);
                }
            }
        }
    }
}