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

// ======================================================================
// DRIVER HARNESS (auto-generated — do not edit)
// ======================================================================

// ============================================================================
// Triangle Counting Driver Harness
// ============================================================================
// This file is appended to the generated count_triangles() function to
// create a compilable program.  It reads a CSR graph from stdin, calls
// count_triangles(), and prints the triangle count to stdout.
//
// Input format (stdin):
//   n m
//   row_offsets[0] row_offsets[1] ... row_offsets[n]
//   col_indices[0] col_indices[1] ... col_indices[m-1]
//
// Output format (stdout):
//   <count>
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <vector>


int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "ERROR: failed to read n, m\n");
        return 1;
    }

    std::vector<int> row_offsets(n + 1);
    for (int i = 0; i <= n; i++) {
        if (scanf("%d", &row_offsets[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read row_offsets[%d]\n", i);
            return 1;
        }
    }

    std::vector<int> col_indices(m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &col_indices[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read col_indices[%d]\n", i);
            return 1;
        }
    }

    long long count = count_triangles(n, row_offsets.data(), col_indices.data());
    printf("%lld\n", count);

    return 0;
}
