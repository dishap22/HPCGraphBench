#include <omp.h>
#include <iostream>

// Function to calculate the sum of elements in an array
int sum(const int* arr, const int size) {
    int sum = 0;
#pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }
    return sum;
}

// Parallelized function to count triangles in the graph
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;
    int* temp_col_indices = new int[n * 3];

    // Copy data from CSR format to temporary array
    for (int i = 0; i < n; ++i) {
        memcpy(temp_col_indices + i * 3, &col_indices[2 * i], sizeof(int));
    }

    // Sort neighbor lists
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        std::sort(temp_col_indices + i * 3, temp_col_indices + i * 3 + 3);
    }

    // Count triangles
    for (int i = 0; i < n; ++i) {
        if (temp_col_indices[i] != -1 && temp_col_indices[i + 1] != -1 && temp_col_indices[i + 2] != -1) {
            num_triangles += sum(&row_offsets[temp_col_indices[i]], 1) *
                             sum(&row_offsets[temp_col_indices[i + 1]], 1) *
                             sum(&row_offsets[temp_col_indices[i + 2]], 1);
        }
    }

    delete[] temp_col_indices;

    return num_triangles;
}