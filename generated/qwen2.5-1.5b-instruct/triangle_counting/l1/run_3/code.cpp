#include <omp.h>
#include <iostream>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables for triangle counting
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i <= n; ++i) {
        int start_index = row_offsets[i];
        int end_index = row_offsets[i + 1];

        while (start_index < end_index) {
            int j = col_indices[start_index++];

            if (j > i && j < end_index) {
                int k = col_indices[j];

                if (k > j && k < end_index) {
                    if (col_indices[k] == i) {
                        num_triangles++;
                    }
                }
            }
        }
    }

    return num_triangles;
}

// Example usage