#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    queue<int> frontier;
    frontier.push(source);
    dist[source] = 0;

    while (!frontier.empty()) {
        int level = dist[frontier.front()];
        frontier.pop();

        #pragma omp parallel for
        for (int i = row_offsets[frontier.front()]; i < row_offsets[frontier.front() + 1]; i++) {
            int v = col_indices[i];
            if (dist[v] == -1) {
                #pragma omp atomic
                dist[v] = level + 1;
                frontier.push(v);
            }
        }
    }
}