#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph using CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    // Iterate over all possible triplets of vertices
    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            // Find the first common neighbor of i and j
            int k = row_offsets[i];
            while (k < row_offsets[j] && col_indices[k] != i) ++k;

            if (k == row_offsets[j]) continue; // No common neighbor found

            // Check if there exists another vertex k such that k is also a neighbor of i and j
            while (k < row_offsets[j] && col_indices[k] != j) ++k;

            if (k == row_offsets[j]) continue; // No second common neighbor found

            // If we have found two more neighbors, increment the triangle count
            ++num_triangles;
        }
    }

    return num_triangles;
}