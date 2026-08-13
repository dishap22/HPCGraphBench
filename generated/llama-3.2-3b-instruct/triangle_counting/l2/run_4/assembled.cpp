#include <iostream>
#include <vector>
#include <algorithm>

// Function to count triangles in the graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total triangle count to 0
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        // Get the start and end indices of the current vertex's neighbors
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        // Iterate over the neighbors of the current vertex
        for (int v = start; v < end; ++v) {
            // Get the start and end indices of the current neighbor's neighbors
            int v_start = row_offsets[v];
            int v_end = row_offsets[v + 1];

            // Iterate over the neighbors of the current neighbor
            for (int w = v_start; w < v_end; ++w) {
                // Check if the current neighbor is greater than the current vertex
                if (col_indices[w] > u) {
                    // Find the intersection of the current vertex's neighbors and the current neighbor's neighbors
                    int intersection_start = std::max(start, v_start);
                    int intersection_end = std::min(end, v_end);

                    // Count the number of common neighbors
                    int common_neighbors = std::min(col_indices[intersection_end] - col_indices[intersection_start],
                                                    std::max(col_indices[v_start], col_indices[start]) - col_indices[intersection_start]);

                    // Add the number of common neighbors to the total triangle count
                    total_triangles += common_neighbors;
                }
            }
        }
    }

    // Return the total triangle count
    return total_triangles;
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
