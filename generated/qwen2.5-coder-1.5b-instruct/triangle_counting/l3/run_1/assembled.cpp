#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;

    // Iterate over all vertices
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        // Get the start and end indices of the current vertex's neighbors
        int start_u = row_offsets[u];
        int end_u = row_offsets[u + 1];

        // Sort the neighbors of the current vertex
        std::sort(col_indices + start_u, col_indices + end_u);

        // Iterate over all neighbors of the current vertex
        for (int i = start_u; i < end_u; ++i) {
            int v = col_indices[i];

            // If v is greater than u, we need to find common neighbors with v
            if (v > u) {
                // Get the start and end indices of the neighbors of v
                int start_v = row_offsets[v];
                int end_v = row_offsets[v + 1];

                // Sort the neighbors of v
                std::sort(col_indices + start_v, col_indices + end_v);

                // Initialize pointers for merging the two sorted lists
                int i = start_u;
                int j = start_v;

                // Merge the two sorted lists and count common neighbors
                while (i < end_u && j < end_v) {
                    int a = col_indices[i];
                    int b = col_indices[j];

                    if (a == b) {
                        count += 1;
                        i++;
                        j++;
                    } else if (a < b) {
                        i++;
                    } else {
                        j++;
                    }
                }
            }
        }
    }

    return count;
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
