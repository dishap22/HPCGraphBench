#include <omp.h>
#include <iostream>

// Function to find the index of the first element greater than x in a sorted array
int find_greater_index(const int* arr, const int size, int x) {
    int lo = 0;
    int hi = size - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] >= x) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the count of triangles
    long long count = 0;

    // Parallel region to iterate through all vertices
    #pragma omp parallel for schedule(static)
    for (int u = 0; u < n; ++u) {
        int local_count = 0;

        // Iterate through all potential neighbors of u
        for (int v = u + 1; v < n; ++v) {
            // Find the indices of the first neighbors of u and v that are greater than v
            int i = find_greater_index(col_indices, row_offsets[u], v);
            int j = find_greater_index(col_indices, row_offsets[v], v);

            // Merge the two neighbor lists to find common neighbors
            while (i < row_offsets[u] && j < row_offsets[v]) {
                int a = col_indices[i];
                int b = col_indices[j];

                if (a == b) {
                    local_count++;
                    i++;
                    j++;
                } else if (a < b) {
                    i++;
                } else {
                    j++;
                }
            }

            // Add the local count to the global count
            count += local_count;
        }
    }

    // Return the total count of triangles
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
