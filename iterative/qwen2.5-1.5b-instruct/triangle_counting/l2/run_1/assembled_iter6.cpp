#include <omp.h>
#include <algorithm>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i <= n; ++i) {
        if (col_indices[i] != i + 1) continue; // Skip self-loops

        int j = i + 1;
        while (j < col_indices[i]) {
            int k = j + 1;

            // Find common neighbors between u and v
            std::set<int> common_neighbors_u_v;
            while (k < col_indices[j]) {
                if (col_indices[k] == j + 1) break;
                common_neighbors_u_v.insert(col_indices[k]);
                k++;
            }

            // Count triangles involving u, v, and any neighbor of v greater than v
            for (int l = j + 1; l < col_indices[i]; ++l) {
                if (common_neighbors_u_v.find(col_indices[l]) != common_neighbors_u_v.end()) {
                    num_triangles += 2; // Two triangles per pair (u, v), (v, w)
                }
            }

            j = k;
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
