#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::queue<int> q;
    std::vector<bool> visited(n, false);
    std::vector<int> dist_vec(n, -1);

    q.push(source);
    visited[source] = true;
    dist_vec[source] = 0;

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        #pragma omp parallel for
        for (int i = row_offsets[current]; i < row_offsets[current + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                q.push(neighbour);
                visited[neighbour] = true;
                dist_vec[neighbour] = dist_vec[current] + 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        dist[i] = dist_vec[i];
    }
}
<jupyter_output>
<empty_output>