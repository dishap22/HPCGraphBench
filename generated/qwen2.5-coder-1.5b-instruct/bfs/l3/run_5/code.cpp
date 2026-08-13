#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(n);
    std::vector<int> next_frontier(n);
    int level = 0;

    // Initialize distances and frontier
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;
    frontier[0] = source;

    while (!frontier.empty()) {
        next_frontier.clear();
        #pragma omp parallel for reduction(+:next_frontier)
        for (int u : frontier) {
            for (int v = row_offsets[u]; v < row_offsets[u + 1]; ++v) {
                if (dist[col_indices[v]] == -1) {
                    dist[col_indices[v]] = level + 1;
                    next_frontier.push_back(col_indices[v]);
                }
            }
        }
        frontier.swap(next_frontier);
        level++;
    }
}