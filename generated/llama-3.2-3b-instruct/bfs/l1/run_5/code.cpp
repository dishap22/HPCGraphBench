#include <iostream>
#include <vector>
#include <cmath>

#define MAX_VERTICES 1000

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int queue_size = row_offsets[i + 1] - row_offsets[i];
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                #pragma omp task
                bfs_helper(v, dist, row_offsets, col_indices, source);
            }
        }
    }
}

void bfs_helper(int v, int* dist, int* row_offsets, int* col_indices, int source) {
    int queue_size = row_offsets[v + 1] - row_offsets[v];
    for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
        int u = col_indices[j];
        if (dist[u] == -1) {
            dist[u] = dist[v] + 1;
            #pragma omp task
            bfs_helper(u, dist, row_offsets, col_indices, source);
        }
    }
}