#include <omp.h>
#include <algorithm>

// Function to count triangles in an undirected graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        std::vector<int> neighbors_i(row_offsets[i + 1] - row_offsets[i]);

        // Sort neighbor vectors
        std::sort(neighbors_i.begin(), neighbors_i.end());

        for (int j = i + 1; j < n; ++j) {
            if (col_indices[j] > col_indices[i]) {
                std::set_intersection(col_indices + i + 1, col_indices + row_offsets[j],
                                       col_indices + i + 1, col_indices + row_offsets[j],
                                       std::back_inserter(neighbors_j));

                // Count triangles involving vertex i
                num_triangles += static_cast<long long>(neighbors_i.size()) * neighbors_j.size();

                // Remove duplicates
                auto it = std::unique(neighbors_j.begin(), neighbors_j.end());
                neighbors_j.erase(it, neighbors_j.end());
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
