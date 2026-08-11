#include <iostream>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1 for all vertices
    #pragma omp parallel for
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }

    // Set distance of source vertex to 0
    dist[source] = 0;

    // Create a queue and enqueue the source vertex
    int queue_size = 1;
    int* queue = new int[queue_size];
    queue[0] = source;

    // Mark the source vertex as visited
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < queue_size; i++) {
        int u = queue[i];

        // Dequeue the vertex
        #pragma omp critical
        {
            if (i < queue_size - 1) {
                queue_size++;
                queue[queue_size - 1] = queue[i + 1];
            }
        }

        // Enqueue all unvisited neighbors of u
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                #pragma omp critical
                {
                    queue_size++;
                    queue[queue_size - 1] = v;
                }
            }
        }
    }

    delete[] queue;
}