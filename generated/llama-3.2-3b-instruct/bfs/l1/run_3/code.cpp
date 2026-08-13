#include <iostream>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Create a vector to store the queue
    std::vector<int> queue;

    // Add the source vertex to the queue
    queue.push_back(source);
    dist[source] = 0;

    // Create a flag to track if the queue is empty
    bool queue_empty = false;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        #pragma omp task
        {
            int vertex = queue[i];
            for (int j = row_offsets[vertex]; j < row_offsets[vertex + 1]; j++) {
                int neighbor = col_indices[j];
                if (dist[neighbor] == -1) {
                    queue.push_back(neighbor);
                    dist[neighbor] = dist[vertex] + 1;
                }
            }
        }
    }

    #pragma omp task
    {
        while (!queue_empty) {
            queue_empty = true;
            for (int i = 0; i < n; i++) {
                if (dist[i] != -1) {
                    queue_empty = false;
                    break;
                }
            }
            for (int i = 0; i < n; i++) {
                if (dist[i] != -1) {
                    for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
                        int neighbor = col_indices[j];
                        if (dist[neighbor] == dist[i] + 1) {
                            queue.push_back(neighbor);
                            dist[neighbor] = dist[i] + 1;
                        }
                    }
                }
            }
        }
    }
}