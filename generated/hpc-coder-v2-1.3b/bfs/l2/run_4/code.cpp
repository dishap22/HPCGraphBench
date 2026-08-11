#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<bool> visited(n, false);
    std::queue<int> q;
    q.push(source);
    visited[source] = true;
    dist[source] = 0;

    #pragma omp parallel
    {
        #pragma omp single
        {
            while (!q.empty()) {
                int current = q.front();
                q.pop();

                #pragma omp for
                for (int i = row_offsets[current]; i < row_offsets[current + 1]; i++) {
                    int neighbour = col_indices[i];
                    if (!visited[neighbour]) {
                        q.push(neighbour);
                        visited[neighbour] = true;
                        dist[neighbour] = dist[current] + 1;
                    }
                }
            }
        }
    }
}