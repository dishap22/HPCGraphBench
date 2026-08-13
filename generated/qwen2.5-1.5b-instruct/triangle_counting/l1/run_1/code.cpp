#include <omp.h>
#include <iostream>

// Function to calculate the number of triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables for tracking triangles
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i <= n; ++i) {
        if (row_offsets[i + 1] - row_offsets[i] > 2) { // Check if there are at least two neighbors for this vertex
            int j = row_offsets[i];
            while (j < row_offsets[i + 1]) {
                int k = col_indices[j++];

                // Check if we have seen this pair before
                if (col_indices[k] == i) continue;

                // Check if the third neighbor exists and forms a triangle
                if (col_indices[col_indices[k]] == i) {
                    num_triangles++;
                }
            }
        }
    }

    return num_triangles;
}

// Example usage