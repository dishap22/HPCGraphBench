#include <omp.h>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(1, source);
    std::vector<int> next_frontier;
    dist[source] = 0;
    int level = 0;

    while (!frontier.empty()) {
        next_frontier.clear();
        #pragma omp parallel for private(next_frontier) shared(frontier)
        for (int u : frontier) {
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
                int v = col_indices[i];
                if (dist[v] == -1) {
                    #pragma omp atomic
                        dist[v] = level + 1;
                    next_frontier.push_back(v);
                }
            }
        }
        std::swap(frontier, next_frontier);
        ++level;
    }
}