#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    queue<int> q;
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);

    q.push(source);
    visited[source] = true;
    dist[source] = 0;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        #pragma omp parallel for
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                q.push(neighbour);
                visited[neighbour] = true;
                dist[neighbour] = dist[current] + 1;
                parent[neighbour] = current;
            }
        }
    }
}