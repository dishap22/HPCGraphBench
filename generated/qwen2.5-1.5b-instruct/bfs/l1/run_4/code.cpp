#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_DIST = 20; // Maximum distance value for vertices

    #pragma omp parallel for collapse(2)
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    dist[source] = 0;

    #pragma omp parallel for reduction(max : max_dist)
    for (int i = 0; i <= n; ++i) {
        int current_vertex = i;
        while (current_vertex != -1 && dist[current_vertex] == -1) {
            int next_vertex = col_indices[current_vertex];
            while (next_vertex != -1) {
                if (dist[row_offsets[next_vertex]] == -1) {
                    dist[row_offsets[next_vertex]] = dist[current_vertex] + 1;
                }
                next_vertex = col_indices[next_vertex];
            }
            current_vertex = row_offsets[current_vertex];
        }
    }
}