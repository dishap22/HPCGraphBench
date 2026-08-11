#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1
    std::fill(dist, dist+n, -1);

    // Set the distance of the source vertex to 0
    dist[source] = 0;

    // Create a queue and enqueue the source vertex
    std::vector<int> queue;
    queue.push_back(source);

    // Perform BFS using OpenMP
#pragma omp parallel for
    for (int i = 0; i < queue.size(); ++i) {
        int u = queue[i];
        for (int j = row_offsets[u]; j < row_offsets[u+1]; ++j) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                queue.push_back(v);
            }
        }
    }
}