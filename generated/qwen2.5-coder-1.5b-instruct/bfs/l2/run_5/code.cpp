#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(n + 1); // Initialize frontier with all vertices as unvisited
    frontier[source] = 0; // Mark source vertex as visited

    while (!frontier.empty()) {
        int current_vertex = frontier.front();
        frontier.erase(frontier.begin()); // Remove the front vertex from the frontier

        #pragma omp parallel for reduction(+:dist[current_vertex])
        for (int i = row_offsets[current_vertex]; i < row_offsets[current_vertex + 1]; ++i) {
            int neighbor = col_indices[i];
            if (dist[neighbor] == -1) { // If neighbor is not yet visited
                frontier.push_back(neighbor); // Add neighbor to the next frontier
                dist[neighbor] = dist[current_vertex] + 1; // Update distance
            }
        }

        #pragma omp barrier // Wait until all threads have processed the current frontier
    }
}