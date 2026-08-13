#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    // Create an array to keep track of which nodes have already been processed
    bool* processed = new bool[n];
    std::iota(processed, processed + n, false); // Initialize all nodes as unprocessed

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        if (!processed[i]) { // If the node hasn't been processed yet
            int j = i;
            while (j != -1 && !processed[j]) { // Process until we reach the end of the list or hit a processed node
                int k = row_offsets[j]; // Get the start index of this node's neighbors
                while (k < row_offsets[j + 1]) { // For each neighbor of this node
                    int neighbor = col_indices[k++];
                    if (dist[neighbor] == -1) { // If the neighbor hasn't been visited yet
                        dist[neighbor] = dist[j] + 1; // Update its distance
                        processed[neighbor] = true; // Mark it as processed
                    }
                }
                j = row_offsets[i]; // Move to the next level of processing
            }
        }
    }

    delete[] processed; // Free memory used for tracking processed nodes
}