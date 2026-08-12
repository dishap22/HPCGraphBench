#include <omp.h>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(1, source);
    std::vector<int> next_frontier;
    std::vector<bool> visited(n, false);
    dist[source] = 0;
    visited[source] = true;
    int level = 0;

    while (!frontier.empty()) {
        next_frontier.clear();
        #pragma omp parallel for schedule(static)
        for (int u : frontier) {
            int local_dist = dist[u] + 1;
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
                int v = col_indices[i];
                if (!visited[v]) {
                    #pragma omp atomic
                    dist[v] = local_dist;
                    visited[v] = true;
                    next_frontier.push_back(v);
                }
            }
        }
        std::swap(frontier, next_frontier);
        ++level;
    }
}