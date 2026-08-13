#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> current_frontier;
    std::vector<int> next_frontier;

    current_frontier.push_back(source);
    dist[source] = 0;

    while (!current_frontier.empty()) {
        #pragma omp parallel for default(none) shared(current_frontier, next_frontier, dist, n, row_offsets, col_indices)
        for (int i = 0; i < current_frontier.size(); ++i) {
            int vertex = current_frontier[i];
            for (int j = row_offsets[vertex]; j < row_offsets[vertex + 1]; ++j) {
                int neighbour = col_indices[j];
                if (dist[neighbour] == -1) {
                    next_frontier.push_back(neighbour);
                    dist[neighbour] = dist[vertex] + 1;
                }
            }
        }

        current_frontier.clear();
        std::swap(current_frontier, next_frontier);
    }
}