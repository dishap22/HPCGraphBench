#include <iostream>
#include <vector>
#include <algorithm>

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
                    // Find the intersection of the current vertex's neighbors and the current neighbor's neighbors
                    int intersection_start = std::max(start, v_start);
                    int intersection_end = std::min(end, v_end);

                    // Count the number of common neighbors
                    int common_neighbors = std::min(col_indices[intersection_end] - col_indices[intersection_start],
                                                    std::max(col_indices[v_start], col_indices[start]) - col_indices[intersection_start]);

                    // Add the number of common neighbors to the total triangle count
                    total_triangles += common_neighbors;
                }
            }
        }
    }

    // Return the total triangle count
    return total_triangles;
}