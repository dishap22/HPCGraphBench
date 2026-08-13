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
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                current_frontier.push_back(v);
                dist[v] = dist[source] + 1;
            }
        }
    }

    #pragma omp barrier

    while (!current_frontier.empty()) {
        #pragma omp parallel for
        for (int v : current_frontier) {
            int start = row_offsets[v];
            int end = row_offsets[v + 1];
            for (int j = start; j < end; j++) {
                int u = col_indices[j];
                if (dist[u] == dist[v] + 1) {
                    dist[u] = dist[v] + 1;
                    current_frontier.push_back(u);
                }
            }
        }

        #pragma omp barrier
        current_frontier.clear();
        for (int v : current_frontier) {
            current_frontier.push_back(v);
        }
    }
}