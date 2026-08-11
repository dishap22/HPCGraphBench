#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue(n + 1, -1); // Initialize distances with -1
    queue[source] = 0; // Set the distance of the source vertex to 0

    #pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        if (queue[i] == -1) continue; // Skip already processed vertices

        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            int neighbor = col_indices[j];
            if (queue[neighbor] == -1) { // If the neighbor is not yet processed
                queue[neighbor] = queue[i] + 1; // Update the distance
                #pragma omp barrier // Wait until all neighbors of the current vertex have been processed
            }
        }
    }

    // Copy the distances from the queue back to the dist array
    for (int i = 0; i <= n; ++i) {
        dist[i] = queue[i];
    }
}