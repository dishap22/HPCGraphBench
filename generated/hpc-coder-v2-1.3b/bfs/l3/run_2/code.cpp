#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::queue<int> queue;
    std::vector<bool> visited(n, false);

    #pragma omp parallel
    {
        #pragma omp single
        {
            queue.push(source);
            visited[source] = true;
            dist[source] = 0;
        }

        #pragma omp while
        while (!queue.empty()) {
            int u = queue.front();
            queue.pop();

            #pragma omp for
            for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
                if (!visited[col_indices[v]]) {
                    queue.push(col_indices[v]);
                    visited[col_indices[v]] = true;
                    dist[col_indices[v]] = dist[u] + 1;
                }
            }
        }
    }
}