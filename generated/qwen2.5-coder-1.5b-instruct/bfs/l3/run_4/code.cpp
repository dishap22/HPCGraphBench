#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(n);
    std::vector<int> next_frontier(n);
    int level = 0;

    // Initialize distances and frontier
    dist[source] = 0;
    frontier[0] = source;

    while (!frontier.empty()) {
        next_frontier.clear();
        #pragma omp parallel for reduction(+:next_frontier)
        for (int i = 0; i < frontier.size(); ++i) {
            int u = frontier[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (dist[v] == -1) {
                    dist[v] = level + 1;
                    next_frontier.push_back(v);
                }
            }
        }

        // Merge local frontiers into global frontier
        #pragma omp atomic
        frontier.insert(frontier.end(), next_frontier.begin(), next_frontier.end());

        level++;
    }
}