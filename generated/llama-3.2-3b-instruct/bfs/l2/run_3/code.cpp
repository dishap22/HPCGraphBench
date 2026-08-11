#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    // Initialize current frontier
    std::vector<int> frontier;
    frontier.push_back(source);

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int v = frontier[i % omp_get_max_threads()];
        int offset = row_offsets[v];
        int next_offset = row_offsets[v + 1];

        for (int j = offset; j < next_offset; j++) {
            int u = col_indices[j];

            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
                frontier.push_back(u);
            }
        }
    }

    // Advance next frontier
    #pragma omp barrier
    for (int i = 0; i < n; i++) {
        int v = frontier[i % omp_get_max_threads()];
        int offset = row_offsets[v];
        int next_offset = row_offsets[v + 1];

        for (int j = offset; j < next_offset; j++) {
            int u = col_indices[j];

            if (dist[u] == dist[v] + 1) {
                frontier.push_back(u);
            }
        }
    }
}