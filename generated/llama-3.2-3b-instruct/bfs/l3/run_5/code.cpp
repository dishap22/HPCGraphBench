#include <iostream>
#include <vector>
#include <atomic>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances and frontier
    std::fill(dist, dist + n, -1);
    dist[source] = 0;
    std::vector<int> frontier = {source};

    int level = 0;
    while (!frontier.empty()) {
        std::atomic<std::vector<int>> next_frontier;
        #pragma omp parallel for
        for (int u : frontier) {
            std::atomic<std::vector<int>> local_next_frontier;
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
                int v = col_indices[i];
                if (dist[v] == -1) {
                    std::atomic_action {
                        dist[v] = level + 1;
                        local_next_frontier.push_back(v);
                    };
                }
            }
            next_frontier = next_frontier;
            next_frontier = local_next_frontier;
        }
        frontier = next_frontier;
        level++;
    }
}