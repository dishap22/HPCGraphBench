#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    #pragma omp parallel for default(none) shared(row_offsets, col_indices, dist, source)
    for (int i = 0; i <= n; ++i) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        while (start < end) {
            int u = col_indices[start++];
            dist[u] = i;
        }
    }

    #pragma omp barrier

    // Process all nodes in level order
    for (int level = 1; level < n; ++level) {
        int prev_level_start = row_offsets[level];
        int prev_level_end = row_offsets[level + 1];

        #pragma omp parallel for default(none) shared(col_indices, dist, prev_level_start, prev_level_end)
        for (int start = prev_level_start; start < prev_level_end; ++start) {
            int u = col_indices[start];
            int new_dist = dist[u] + 1;

            #pragma omp critical
            {
                if (new_dist != -1 && dist[u] == -1) { // Only add if it hasn't been seen before
                    dist[u] = new_dist;
                }
            }
        }
    }
}