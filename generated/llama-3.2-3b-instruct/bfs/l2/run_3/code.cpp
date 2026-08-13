#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int v = q.front();
        q.pop();

        #pragma omp barrier

        for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
            int u = col_indices[j];
            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
        }
    }
}