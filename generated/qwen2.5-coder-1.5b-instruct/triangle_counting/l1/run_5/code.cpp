#include <iostream>
#include <vector>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        // Get the start and end indices of the current vertex's neighbours
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Iterate over all pairs of neighbours
        for (int j = start; j < end - 1; ++j) {
            for (int k = j + 1; k < end; ++k) {
                // Check if the two neighbours form a triangle with the current vertex
                if (col_indices[j] == col_indices[k]) {
                    num_triangles++;
                }
            }
        }
    }

    return num_triangles;
}