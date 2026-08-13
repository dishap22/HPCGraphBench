#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue;
    queue.push_back(source);
    dist[source] = 0;

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n; ++i) {
        int current = queue[0];
        queue.erase(queue.begin());

        #pragma omp critical
        {
            for (int j = row_offsets[current]; j < row_offsets[current + 1]; ++j) {
                int neighbor = col_indices[j];
                if (dist[neighbor] == -1) {
                    dist[neighbor] = dist[current] + 1;
                    queue.push_back(neighbor);
                }
            }
        }
    }
}