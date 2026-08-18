#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(n, -1);
    frontier[source] = 0;
    int level = 0;

    while (!frontier.empty()) {
        std::vector<int> next_frontier;
        #pragma omp parallel for reduction(+:next_frontier)
        for (int i : frontier) {
            if (i == -1) continue;
            for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
                int neighbor = col_indices[j];
                if (dist[neighbor] == -1) {
                    dist[neighbor] = level + 1;
                    next_frontier.push_back(neighbor);
                }
            }
        }

        frontier.swap(next_frontier);
        ++level;
    }
}