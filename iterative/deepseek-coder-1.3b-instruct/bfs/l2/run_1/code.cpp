#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::queue<int> frontier;
    frontier.push(source);
    visited[source] = true;
    dist[source] = 0;

    while (!frontier.empty()) {
        int level = omp_get_thread_num();
        int current_size = frontier.size();

        #pragma omp barrier

        for (int i = 0; i < current_size; ++i) {
            int current_vertex = frontier.front();
            frontier.pop();

            for (int j = row_offsets[current_vertex]; j < row_offsets[current_vertex + 1]; ++j) {
                int neighbour = col_indices[j];

                if (!visited[neighbour]) {
                    frontier.push(neighbour);
                    visited[neighbour] = true;
                    dist[neighbour] = dist[current_vertex] + 1;
                }
            }
        }

        #pragma omp barrier
    }
}