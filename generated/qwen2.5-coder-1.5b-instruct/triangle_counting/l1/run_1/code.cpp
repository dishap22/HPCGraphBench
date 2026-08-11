#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    // Iterate over all vertices
    for (int i = 0; i < n; ++i) {
        // Get the start and end indices of the current vertex's neighbours
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Iterate over all pairs of neighbours for the current vertex
        #pragma omp parallel for reduction(+:num_triangles)
        for (int j = start; j < end; ++j) {
            int neighbor1 = col_indices[j];

            // Iterate over all other vertices that have been processed so far
            for (int k = j + 1; k < end; ++k) {
                int neighbor2 = col_indices[k];

                // Check if the two neighbours form a triangle with the current vertex
                if (neighbor1 != neighbor2 && neighbor1 != i && neighbor2 != i) {
                    num_triangles++;
                }
            }
        }
    }

    return num_triangles;
}