#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 20;
    std::vector<int> level(MAX_LEVEL); // Level number of this node

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n + 1; ++i) {
        level[i] = -1; // Unreachable nodes start with -1
    }

    level[source] = 0;

    while (!std::all_of(level.begin(), level.end(), [](int x){ return x == -1; })) { // While there are still unvisited nodes
        int cur_level_size = std::distance(level.begin(), std::find(level.begin(), level.end(), -1)); // Number of nodes at current level
        int next_level_size = 0; // Number of nodes at next level

        #pragma omp parallel for reduction(+:next_level_size)
        for (int i = 0; i < cur_level_size; ++i) {
            int u = level[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (level[v] == -1) { // If v hasn't been visited yet
                    level[v] = level[u] + 1; // Set its level as one higher than u's
                    next_level_size++; // Increment size of next level
                }
            }
        }

        #pragma omp critical
        {
            std::swap(level, level + next_level_size); // Move all nodes up one level
        }
    }
}