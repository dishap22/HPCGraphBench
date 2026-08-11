#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances and set source's distance to 0
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    std::vector<int> queue;
    queue.push_back(source);

    while (!queue.empty()) {
        int u = queue[0];
        queue.erase(queue.begin());

        for (int v : col_indices[row_offsets[u]]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue.push_back(v);
            }
        }
    }
}