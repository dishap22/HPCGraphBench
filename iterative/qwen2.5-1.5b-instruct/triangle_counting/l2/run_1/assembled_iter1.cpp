#include <omp.h>
#include <vector>

// Function to count triangles in an undirected graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    std::vector<int> common_neighbors(n + 1, 0); // Common neighbors array per vertex
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i <= n; ++i) {
        if (common_neighbors[i] == 0) continue; // Skip if no common neighbors

        // Find common neighbors between current vertex and its neighbors
        auto it1 = std::lower_bound(col_indices + row_offsets[i], col_indices + row_offsets[i + 1], i);
        auto it2 = std::lower_bound(col_indices + row_offsets[i], col_indices + row_offsets[i + 1], *it1);

        while (it1 != col_indices + row_offsets[i + 1]) {
            if (*it1 > *it2) break;
            if (*it1 == *it2) {
                common_neighbors[*it1]++;
                common_neighbors[*it2]++;
                total_triangles += common_neighbors[*it1];
                ++it1;
                ++it2;
            } else {
                ++it1;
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
