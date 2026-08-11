#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Create a barrier for synchronization
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    // Initialize the current frontier
    std::vector<int> frontier;
    frontier.push_back(source);
    dist[source] = 0;

    #pragma omp barrier

    while (!frontier.empty()) {
        int size = frontier.size();
        #pragma omp parallel for reduction(merge:dist)
        for (int i = 0; i < size; i++) {
            int v = frontier[i];
            for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
                int u = col_indices[j];
                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    frontier.push_back(u);
                }
            }
        }
        #pragma omp barrier
        frontier.erase(frontier.begin());
    }
}