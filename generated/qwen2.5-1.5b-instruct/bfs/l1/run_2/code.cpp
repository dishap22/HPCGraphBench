#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_DIST = 20; // Adjust this value as needed

    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    dist[source] = 0;

#pragma omp parallel for reduction(+:dist)
    for (int i = 0; i <= n; ++i) {
        if (dist[i] == -1) { // If not visited yet
            int start_vertex = i;
            int current_dist = dist[start_vertex];

            while (current_dist != MAX_DIST && start_vertex >= 0) {
                int next_vertex = col_indices[start_vertex];
                while (next_vertex >= 0) {
                    if (dist[next_vertex] == -1) {
                        dist[next_vertex] = current_dist + 1;
                    }
                    next_vertex = row_offsets[start_vertex + 1];
                }
                start_vertex = col_indices[--start_vertex];
            }
        }
    }
}