#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Create a queue to hold vertices to be processed
    std::queue<int> queue;

    // Initialize the current frontier
    std::vector<bool> current_frontier(n, false);

    // Add the source vertex to the queue and mark it as visited
    queue.push(source);
    current_frontier[source] = true;

    // Initialize the distance of the source vertex to 0
    dist[source] = 0;

    // Create a barrier to synchronize threads at the end of each level
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        #pragma omp parallel for reduction(merge: current_frontier)
        for (int j = start; j < end; j++) {
            int v = col_indices[j];

            if (!current_frontier[v]) {
                queue.push(v);
                current_frontier[v] = true;
                dist[v] = dist[source] + 1;
            }
        }
    }

    // Advance the current frontier to the next level
    #pragma omp barrier

    while (!queue.empty()) {
        int v = queue.front();
        queue.pop();

        #pragma omp parallel for reduction(merge: current_frontier)
        for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
            int u = col_indices[j];

            if (!current_frontier[u]) {
                queue.push(u);
                current_frontier[u] = true;
                dist[u] = dist[v] + 1;
            }
        }

        #pragma omp barrier
    }
}