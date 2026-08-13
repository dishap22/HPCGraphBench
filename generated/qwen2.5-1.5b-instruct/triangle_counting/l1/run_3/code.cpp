#include <omp.h>
#include <iostream>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables for triangle counting
    long long num_triangles = 0;
    int i, j;

    #pragma omp parallel for reduction(+:num_triangles)
    for (i = 0; i < n; ++i) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Check all pairs of vertices connected by an edge
        for (j = start; j < end; ++j) {
            if (col_indices[j] == i) { // Skip self-loops
                continue;
            }

            // Find other vertices that form a triangle with the current pair
            int k = col_indices[j];
            while (k != -1 && k != i) {
                if (col_indices[k] == i || col_indices[k] == j) {
                    break;
                }
                num_triangles++;
                k = col_indices[k];
            }
        }
    }

    return num_triangles;
}