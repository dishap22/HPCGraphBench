#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }

    // Set distance of source to 0
    dist[source] = 0;

    // Create a queue and enqueue the source
    std::queue<int> queue;
    queue.push(source);

    // Create a flag to track if the queue is empty
    bool queue_empty = false;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        while (!queue_empty) {
            int u = queue.front();
            queue.pop();
            queue_empty = false;

            #pragma omp for schedule(static)
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
                int v = col_indices[j];
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    queue.push(v);
                    queue_empty = true;
                }
            }
        }
    }
}