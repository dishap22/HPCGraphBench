#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;
    std::vector<int> degree(n + 1, 0);

    // Calculate degrees of all vertices
    for (int i = 1; i <= n; ++i) {
        degree[i] = row_offsets[i + 1] - row_offsets[i];
    }

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            if (degree[j] >= 2 && degree[i] >= 2) {
                int k = row_offsets[j];
                while (k < row_offsets[j + 1]) {
                    if (col_indices[k] == i) {
                        num_triangles += degree[i] * degree[j] - degree[i] * degree[k] - degree[j] * degree[k];
                        break;
                    }
                    k++;
                }
            }
        }
    }

    return num_triangles / 6; // Since each triangle is counted three times
}