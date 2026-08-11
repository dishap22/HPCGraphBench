#include <iostream>
#include <vector>
#include <numeric>

// Function to count triangles in the graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total triangle count to 0
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        // Get the range of indices for vertex u's neighbors
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        // Iterate over each neighbor v of u
        for (int v = start; v < end; ++v) {
            // Get the range of indices for vertex v's neighbors
            start = row_offsets[v];
            end = row_offsets[v + 1];

            // Iterate over each neighbor w of v
            for (int w = start; w < end; ++w) {
                // Check if w > v (to ensure u < v < w)
                if (w > v) {
                    // Count the common neighbors of u and v among vertices w > v
                    int common_neighbors = std::upper_bound(col_indices + w, col_indices + end, col_indices + v) - col_indices - 1;

                    // Add the count of common neighbors to the total triangle count
                    total_triangles += common_neighbors;
                }
            }
        }
    }

    return total_triangles;
}