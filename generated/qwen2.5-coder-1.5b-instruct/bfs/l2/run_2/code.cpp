#include <iostream>
#include <vector>
#include <omp.h>

// Function to perform BFS in parallel using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances with -1
    std::fill(dist, dist + n, -1);

    // Create a queue for BFS
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    // Process vertices until the queue is empty
    while (!queue.empty()) {
        int current = queue.front();
        queue.pop_front();

        // Explore all neighbors of the current vertex
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; ++i) {
            int neighbor = col_indices[i];
            // Check if the neighbor has not been visited yet
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[current] + 1;
                queue.push_back(neighbor);
            }
        }

        // Barrier to synchronize threads at the end of each level
        #pragma omp barrier
    }
}