#include <omp.h>
#include <iostream>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    #pragma omp parallel for reduction(+:triangle_count)
    for (int i = 0; i < n; ++i) {
        // Count triangles involving vertex i
        for (int j = 0; j < row_offsets[i + 1] - row_offsets[i]; ++j) {
            int v = col_indices[2 * j];
            if (v == i || v > i) continue;

            // Check if there exists another vertex w such that (i, v), (i, w), (w, v) form a triangle
            for (int k = 0; k < row_offsets[v + 1] - row_offsets[v]; ++k) {
                int u = col_indices[2 * k + 1];
                if (u == i || u > i) continue;

                // If all three vertices are distinct, increment the triangle counter
                if (col_indices[2 * k] != col_indices[2 * k + 1]) {
                    triangle_count++;
                }
            }
        }
    }

    return triangle_count;
}

// Example usage