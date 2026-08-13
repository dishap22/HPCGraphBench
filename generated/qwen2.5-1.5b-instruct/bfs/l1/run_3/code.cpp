#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_DISTANCE = 100; // Adjust this value as needed

    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    dist[source] = 0;

#pragma omp parallel for reduction(+:dist)
    for (int i = 0; i <= n; ++i) {
        if (dist[i] == -1) { // If unvisited
            int current_vertex = i;
            int current_distance = dist[current_vertex];

            while (current_distance != MAX_DISTANCE && current_vertex >= 0) {
                int next_vertex = col_indices[row_offsets[current_vertex]];
                dist[next_vertex] = current_distance + 1;

                current_vertex = next_vertex;
                current_distance = dist[current_vertex];
            }
        }
    }
}