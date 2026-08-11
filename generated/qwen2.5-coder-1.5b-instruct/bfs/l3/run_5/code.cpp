#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> queue(n); // Queue to store vertices to visit
    std::fill(dist, dist+n, -1); // Initialize distances to -1

    dist[source] = 0; // Set the distance of the source vertex to 0
    queue[0] = source; // Enqueue the source vertex

    while (!queue.empty()) {
        int u = queue.front(); // Dequeue the front vertex
        queue.erase(queue.begin()); // Remove the front vertex from the queue

        #pragma omp parallel for reduction(+:dist[col_indices[u]])
        for (int i = row_offsets[u]; i < row_offsets[u+1]; ++i) {
            int v = col_indices[i];
            if (dist[v] == -1) { // If the distance of the neighbor is still -1
                dist[v] = dist[u] + 1; // Update the distance
                queue.push_back(v); // Enqueue the neighbor
            }
        }
    }
}