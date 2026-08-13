#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    #pragma omp parallel for default(none) shared(row_offsets, col_indices, dist, source)
    for (int i = 0; i <= n; ++i) {
        if (dist[i] == -1) continue;

        // Get the start index of neighbors for this vertex
        int start_idx = row_offsets[i];
        int end_idx = row_offsets[i + 1];

        // Process all neighbors within the current level
        for (int j = start_idx; j < end_idx; ++j) {
            int neighbor = col_indices[j];

            // Check if the neighbor hasn't been visited yet
            if (dist[neighbor] == -1) {
                // Update its distance and add it to the next frontier
                dist[neighbor] = dist[i] + 1;
                #pragma omp critical
                {
                    // Add the neighbor to the next frontier
                    int next_frontier_start = row_offsets[neighbor];
                    int next_frontier_end = row_offsets[neighbor + 1];
                    for (int k = next_frontier_start; k < next_frontier_end; ++k) {
                        int next_neighbor = col_indices[k];
                        row_offsets[next_neighbor]++;
                    }
                }
            }
        }
    }
}