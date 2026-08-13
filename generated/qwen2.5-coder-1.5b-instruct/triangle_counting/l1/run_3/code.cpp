#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    // Iterate over all vertices
    for (int i = 0; i < n; ++i) {
        // Get the start and end indices of the vertex's neighbours
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Iterate over all pairs of neighbours
        #pragma omp parallel for reduction(+:num_triangles)
        for (int j = start; j < end - 1; ++j) {
            for (int k = j + 1; k < end; ++k) {
                // Check if the third neighbour exists and is also a neighbour of the first two
                if (col_indices[k] > col_indices[j] && col_indices[k] <= col_indices[end - 1]) {
                    ++num_triangles;
                }
            }
        }
    }

    return num_triangles;
}