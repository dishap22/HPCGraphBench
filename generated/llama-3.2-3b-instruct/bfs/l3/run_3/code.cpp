#include <iostream>
#include <vector>
#include <atomic>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    std::vector<std::atomic<int>> frontier;
    int level = 0;

    #pragma omp parallel for
    for (int u : frontier) {
        std::vector<std::atomic<int>> local_next_frontier;
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
            int v = col_indices[i];
            if (dist[v] == -1) {
                std::atomic_store(&dist[v], level + 1);
                local_next_frontier.push_back(v);
            }
        }
        frontier = local_next_frontier;
        level++;
    }
}