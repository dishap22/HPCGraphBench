#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> visited(n, -1);
    std::queue<int> q;
    q.push(source);
    visited[source] = 0;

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
                    if (visited[neighbour] == -1) {
                        q.push(neighbour);
                        visited[neighbour] = visited[current] + 1;
                    }
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        dist[i] = visited[i];
    }
}