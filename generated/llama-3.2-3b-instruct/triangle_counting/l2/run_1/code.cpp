#include <iostream>
#include <vector>
#include <numeric>

// Function to count triangles in the graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total triangle count to 0
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        // Get the start and end indices of the current vertex's neighbors
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        // Iterate over the neighbors of the current vertex
        for (int v = start; v < end; ++v) {
            // Get the start and end indices of the current neighbor's neighbors
            int v_start = row_offsets[v];
            int v_end = row_offsets[v + 1];

            // Iterate over the neighbors of the current neighbor
            for (int w = v_start; w < v_end; ++w) {
                // Check if the current neighbor is greater than the current vertex
                if (col_indices[w] > u) {
                    // Count the common neighbors of the current vertex and the current neighbor
                    int common_neighbors = std::upper_bound(col_indices + v_start, col_indices + v_end, col_indices[w]) - col_indices;
                    total_triangles += common_neighbors;
                }
            }
        }
    }

    return total_triangles;
}