#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    // Create an array to keep track of which nodes have already been processed
    bool* processed = new bool[n];
    std::iota(processed, processed + n, false); // Initialize all elements as false

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        if (!processed[i]) { // If the node hasn't been processed yet
            int j = i;
            while (j != -1) { // Continue until we reach a node without neighbors
                j = row_offsets[j]; // Move to the next group of neighbors
                for (int k = col_indices[j]; k < col_indices[j + 1]; ++k) { // Process each neighbor
                    int neighbor = col_indices[j + 1] > k ? col_indices[j + 1] : k; // Ensure it doesn't go out of bounds
                    if (dist[neighbor] == -1) { // If the neighbor hasn't been processed yet
                        dist[neighbor] = dist[i] + 1; // Update its distance
                        processed[neighbor] = true; // Mark it as processed
                    }
                }
            }
        }
    }

    delete[] processed; // Free memory used for processing status
}