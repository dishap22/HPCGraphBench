#include <iostream>
#include <vector>
#include <queue>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    // Initialize mutex for safe access to shared data
    std::mutex mtx;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        #pragma omp for schedule(static) collapse(2)
        for (int j = start; j < end; j++) {
            int v = col_indices[j];

            #pragma omp critical
            {
                if (dist[v] == -1) {
                    q.push(v);
                    dist[v] = dist[source] + 1;
                }
            }
        }
    }

    #pragma omp barrier

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        #pragma omp critical
        {
            for (int i = row_offsets[v]; i < row_offsets[v + 1]; i++) {
                int u = col_indices[i];

                if (dist[u] == -1) {
                    dist[u] = dist[v] + 1;
                    q.push(u);
                }
            }
        }
    }
}