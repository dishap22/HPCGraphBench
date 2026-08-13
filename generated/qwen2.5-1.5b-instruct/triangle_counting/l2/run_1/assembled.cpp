#include <omp.h>
#include <algorithm>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;
    int i, j;

    // Outer loop over all vertices
    #pragma omp parallel for reduction(+:num_triangles)
    for (i = 0; i < n; ++i) {
        // Inner loop over all possible pairs of neighbors for vertex i
        for (j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            int neighbor = col_indices[j];
            if (neighbor > i) {
                // Find common neighbors between i and neighbor
                auto it_neighbor = std::lower_bound(col_indices + i + 1, col_indices + row_offsets[i + 1], neighbor);
                auto it_i = std::lower_bound(col_indices + i + 1, col_indices + row_offsets[i + 1], i);

                // Count triangles involving i and neighbor
                while (it_neighbor != col_indices + row_offsets[i + 1] && *it_neighbor == neighbor) {
                    ++it_neighbor;
                    --it_i;
                    if (*it_i >= neighbor) {
                        num_triangles += 3LL * (i - *it_i);
                    }
                }

                // Count triangles involving i and itself with another neighbor
                if (i != neighbor) {
                    num_triangles += 2LL * (i - *it_i);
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
