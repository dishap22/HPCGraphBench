#include <omp.h>
#include <vector>
#include <queue>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue;
    queue.push_back(source);

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < queue.size(); i++) {
        int u = queue[i];
        dist[u] = 0;

        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];

            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue.push_back(v);
            }
        }
    }
}