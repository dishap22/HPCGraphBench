#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    // Create a flag to track if the current frontier is empty
    bool frontier_empty = false;

    #pragma omp parallel for
    for (int level = 0; level < n; level++) {
        #pragma omp barrier

        if (frontier_empty) {
            continue;
        }

        int num_vertices = row_offsets[level + 1] - row_offsets[level];
        int num_threads = omp_get_max_threads();

        #pragma omp parallel for num_threads(num_threads)
        for (int i = row_offsets[level]; i < row_offsets[level + 1]; i++) {
            int v = col_indices[i];
            if (dist[v] == -1) {
                q.push(v);
                dist[v] = level;
            }
        }

        frontier_empty = true;

        #pragma omp barrier

        #pragma omp parallel for num_threads(num_threads)
        for (int i = 0; i < num_threads; i++) {
            int v;
            #pragma omp task
            {
                while (!q.empty()) {
                    v = q.front();
                    q.pop();
                    #pragma omp critical
                    {
                        for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
                            int u = col_indices[j];
                            if (dist[u] == -1) {
                                dist[u] = dist[v] + 1;
                                q.push(u);
                            }
                        }
                    }
                }
            }
        }
    }
}