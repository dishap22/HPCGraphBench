#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total number of triangles
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        int start_index = row_offsets[i];
        int end_index = row_offsets[i + 1];

        // Extract the current vertex's neighbor list
        std::vector<int> neighbors_i(col_indices + start_index, col_indices[end_index]);

        // Sort the neighbor list
        std::sort(neighbors_i.begin(), neighbors_i.end());

        // Iterate through each neighbor of vertex i
        for (int j = i + 1; j < n; ++j) {
            if (col_indices[j] > i) {
                // Extract the neighbor's neighbor list
                std::vector<int> neighbors_j(col_indices + col_indices[j], col_indices[col_indices[j] + 1]);

                // Sort the neighbor list
                std::sort(neighbors_j.begin(), neighbors_j.end());

                // Find the common neighbors between vertex i and vertex j
                auto it = std::set_intersection(neighbors_i.begin(), neighbors_i.end(),
                                                neighbors_j.begin(), neighbors_j.end(),
                                                std::back_inserter(std::vector<int>()));

                // Count the number of common neighbors
                int num_common_neighbors = it.size();

                // Add the number of common neighbors to the total triangles
                total_triangles += num_common_neighbors;
            }
        }
    }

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
