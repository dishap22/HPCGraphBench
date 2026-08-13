#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    // Iterate over all possible triplets of vertices
    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                // Check if the three vertices form a triangle
                if ((row_offsets[j] <= row_offsets[k]) && (col_indices[row_offsets[j]] <= col_indices[row_offsets[k]]) &&
                    (col_indices[row_offsets[i]] <= col_indices[row_offsets[k]])) {
                    ++num_triangles;
                }
            }
        }
    }

    return num_triangles;
}