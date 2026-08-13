#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    #pragma omp parallel
    {
        #pragma omp single
        {
            queue<int> frontier;
            frontier.push(source);
            dist[source] = 0;
            while (!frontier.empty()) {
                int u = frontier.front();
                frontier.pop();
                #pragma omp for
                for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                    int v = col_indices[i];
                    if (dist[v] == -1) {
                        #pragma omp atomic
                        dist[v] = dist[u] + 1;
                        frontier.push(v);
                    }
                }
            }
        }
    }
}