#include <iostream>
#include <vector>
#include <algorithm>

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
        for (int i = start; i < end; ++i) {
            int v = col_indices[i];

            // Skip if v is less than or equal to u
            if (v <= u) {
                continue;
            }

            // Get the range of indices for vertex v's neighbors
            start = row_offsets[v];
            end = row_offsets[v + 1];

            // Iterate over each neighbor w of v
            for (int j = start; j < end; ++j) {
                int w = col_indices[j];

                // Skip if w is less than or equal to u or v
                if (w <= u || w <= v) {
                    continue;
                }

                // Increment the total triangle count
                total_triangles += 1;
            }
        }
    }

    return total_triangles;
}