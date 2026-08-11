#include <iostream>
#include <vector>
#include <cmath>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; row_offsets[i + 1] - row_offsets[i] != 0; j++) {
            int neighbor = col_indices[j];
            if (dist[neighbor] == -1) {
                #pragma omp critical
                {
                    dist[neighbor] = dist[i] + 1;
                }
            }
        }
    }
}