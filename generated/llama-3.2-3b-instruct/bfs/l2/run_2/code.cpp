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

    // Create a vector to store the current frontier
    std::vector<int> current_frontier;
    current_frontier.push_back(source);

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        // Create a vector to store the next frontier
        std::vector<int> next_frontier;

        #pragma omp barrier

        // Process each vertex in the current frontier
        for (int vertex : current_frontier) {
            // Get the range of indices for the current vertex
            int start = row_offsets[vertex];
            int end = row_offsets[vertex + 1];

            // Explore each neighbour of the current vertex
            for (int j = start; j < end; j++) {
                int neighbour = col_indices[j];
                // Check if the neighbour has not been visited yet
                if (dist[neighbour] == -1) {
                    // Update the distance of the neighbour
                    dist[neighbour] = dist[vertex] + 1;
                    next_frontier.push_back(neighbour);
                }
            }
        }

        // Update the current frontier and next frontier
        current_frontier = next_frontier;
    }
}