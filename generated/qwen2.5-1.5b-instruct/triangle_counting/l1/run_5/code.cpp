#include <omp.h>
#include <iostream>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables for triangle counting
    long long num_triangles = 0;
    int i, j;

    #pragma omp parallel for reduction(+:num_triangles)
    for (i = 0; i < n; ++i) {
        int start_index = row_offsets[i];
        int end_index = row_offsets[i + 1];

        while (start_index < end_index) {
            int u = col_indices[start_index++];
            int v = col_indices[start_index++];

            if (u == v) continue; // Skip self-loops

            // Check for triangles involving vertex u
            for (j = 0; j < col_indices[end_index - 1] - col_indices[u]; ++j) {
                int w = col_indices[j + u + 1];
                if (w > v && w != u) { // Ensure w is different from u and v
                    num_triangles++;
                }
            }

            // Check for triangles involving vertex v
            for (j = 0; j < col_indices[end_index - 1] - col_indices[v]; ++j) {
                int w = col_indices[j + v + 1];
                if (w > u && w != v) { // Ensure w is different from u and v
                    num_triangles++;
                }
            }
        }
    }

    return num_triangles;
}