#include <iostream>
#include <vector>
#include <omp.h>

// Function to count triangles in an undirected graph represented in CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long num_triangles = 0;

    // Iterate over all vertices
    for (int i = 0; i < n; ++i) {
        // Get the start and end indices of the current vertex's neighbours
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Iterate over all pairs of neighbours for the current vertex
        #pragma omp parallel for reduction(+:num_triangles)
        for (int j = start; j < end; ++j) {
            int neighbor1 = col_indices[j];

            // Iterate over all other vertices that have been processed so far
            for (int k = j + 1; k < end; ++k) {
                int neighbor2 = col_indices[k];

                // Check if the two neighbours form a triangle with the current vertex
                if (neighbor1 != neighbor2 && neighbor1 != i && neighbor2 != i) {
                    num_triangles++;
                }
            }
        }
    }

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
