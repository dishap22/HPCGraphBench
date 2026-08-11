#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    queue<int> q;
    vector<bool> visited(n, false);
    vector<int> level(n, -1);

    q.push(source);
    visited[source] = true;
    level[source] = 0;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        for (int i = row_offsets[current]; i < row_offsets[current + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                q.push(neighbour);
                visited[neighbour] = true;
                level[neighbour] = level[current] + 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (level[i] == -1) {
            dist[i] = -1;
        } else {
            dist[i] = level[i];
        }
    }
}
<jupyter_output>
<empty_output>