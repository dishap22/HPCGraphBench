#include <omp.h>
#include <iostream>

// Function to find the intersection of two sorted arrays
int findIntersection(const int* arr1, const int* arr2, int len1, int len2) {
    int i = 0;
    int j = 0;
    while (i < len1 && j < len2) {
        if (arr1[i] == arr2[j]) return arr1[i];
        else if (arr1[i] < arr2[j]) ++i;
        else ++j;
    }
    return -1;
}

// Parallelized function to count triangles in an undirected graph
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int u = 0; u < n; ++u) {
        int start_u = row_offsets[u];
        int end_u = row_offsets[u + 1];

        for (int v = u + 1; v < n; ++v) {
            int start_v = row_offsets[v];
            int end_v = row_offsets[v + 1];

            // Find common neighbors between u and v
            int common_neighbors = 0;
            for (int w = start_v; w < end_v; ++w) {
                int index_w = col_indices[w];
                if (index_w > start_u && index_w <= end_u) {
                    common_neighbors++;
                }
            }

            // Check if there are enough common neighbors to form a triangle
            if (common_neighbors >= 3) {
                num_triangles += common_neighbors * (common_neighbors - 1) / 2;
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
