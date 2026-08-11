#include <omp.h>
#include <vector>
#include <queue>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue(n);
    std::vector<bool> visited(n, false);
    dist[source] = 0;
    queue[0] = source;
    int head = 0, tail = 1;

    while (head < tail) {
        int u = queue[head++];
        visited[u] = true;

        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
            int v = col_indices[i];
            if (!visited[v]) {
                dist[v] = dist[u] + 1;
                queue[tail++] = v;
            }
        }
    }
}