#include <iostream>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Create a queue and enqueue the source node
    int* queue = new int[n];
    int front = 0, rear = 0;
    queue[rear++] = source;

    while (front < rear) {
        int u = queue[front++];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue[rear++] = v;
            }
        }
    }

    delete[] queue;
}