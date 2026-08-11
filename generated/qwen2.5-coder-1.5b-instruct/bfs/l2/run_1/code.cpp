#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop_front();

        #pragma omp parallel for
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; ++i) {
            int neighbor = col_indices[i];
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                dist[neighbor] = dist[current] + 1;
                queue.push_back(neighbor);
            }
        }

        // Barrier to ensure all threads have processed the current frontier before advancing to the next level
        #pragma omp barrier
    }
}