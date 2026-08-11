#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::queue<int> queue;
    queue.push(source);
    dist[source] = 0;

    #pragma omp parallel
    {
        #pragma omp single
        {
            while (!queue.empty()) {
                int u = queue.front();
                queue.pop();
                #pragma omp for
                for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
                    if (dist[col_indices[v]] == -1) {
                        dist[col_indices[v]] = dist[u] + 1;
                        queue.push(col_indices[v]);
                    }
                }
            }
        }
    }
}
<jupyter_output>
<empty_output>