#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    while (!queue.empty()) {
        int current = queue.front();
        queue.erase(queue.begin());

        #pragma omp parallel for schedule(dynamic)
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; ++i) {
            int neighbor = col_indices[i];
            if (dist[neighbor] == -1) {
                queue.push_back(neighbor);
                dist[neighbor] = dist[current] + 1;
            }
        }
    }
}