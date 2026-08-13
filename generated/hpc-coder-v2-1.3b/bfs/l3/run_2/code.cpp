#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier;
    std::vector<int> local_next_frontier;
    std::vector<int> next_frontier;
    int level = 0;

    frontier.push_back(source);
    dist[source] = 0;

    while (!frontier.empty()) {
        #pragma omp parallel for shared(frontier, next_frontier, level) private(local_next_frontier)
        for (int i = 0; i < frontier.size(); i++) {
            int u = frontier[i];
            for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
                if (dist[v] == -1) {
                    dist[v] = level + 1;
                    local_next_frontier.push_back(v);
                }
            }
        }

        #pragma omp critical
        {
            next_frontier.swap(local_next_frontier);
        }

        #pragma omp single
        {
            frontier.swap(next_frontier);
            level++;
        }
    }
}