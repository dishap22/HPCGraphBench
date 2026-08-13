#include <omp.h>
#include <iostream>

// Function to initialize distances array for BFS
void initDistances(int* dist, int n) {
    for (int i = 0; i <= n; ++i)
        dist[i] = -1;
}

// Parallelized breadth-first search algorithm using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
#pragma omp parallel for reduction(+:dist[source])
    for (int v = 0; v <= n; ++v) {
        if (v == source) {
            dist[v] = 0;
            continue;
        }
        bool visited[n + 1];
        memset(visited, false, sizeof(visited));

        // Mark the current node as visited
        visited[source] = true;

        #pragma omp critical
        {
            for (int j = 0; j < row_offsets[v]; ++j) {
                int u = col_indices[j];
                if (!visited[u]) {
                    dist[u] = dist[source] + 1;
                    visited[u] = true;
                }
            }
        }
    }
}