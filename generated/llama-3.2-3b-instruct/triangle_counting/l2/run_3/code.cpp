#include <iostream>
#include <vector>
#include <algorithm>

// Function to count triangles in the graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total triangle count to 0
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        // Get the start and end indices for vertex u's neighbors
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        // Iterate over each neighbor v of vertex u
        for (int v = start; v < end; ++v) {
            // Get the start and end indices for vertex v's neighbors
            int v_start = row_offsets[v];
            int v_end = row_offsets[v + 1];

            // Iterate over each neighbor w of vertex v
            for (int w = v_start; w < v_end; ++w) {
                // Check if w > v (to ensure w > u)
                if (w > v) {
                    // Get the start and end indices for vertex w's neighbors
                    int w_start = row_offsets[w];
                    int w_end = row_offsets[w + 1];

                    // Find the intersection of the two sorted lists
                    int intersection_start = std::max(v_start, w_start);
                    int intersection_end = std::min(v_end, w_end);

                    // Count the number of common neighbors
                    int common_neighbors = std::min(v_end, w_end) - std::max(v_start, w_start);

                    // Add the number of common neighbors to the total triangle count
                    total_triangles += common_neighbors;
                }
            }
        }
    }

    // Return the total triangle count
    return total_triangles;
}