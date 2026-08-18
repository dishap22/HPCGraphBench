#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    std::vector<int> adj_list(n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            adj_list[i] = v;
        }
    }

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; u++) {
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            int w = col_indices[v];
            int common_neighbours = 0;
            int start = std::lower_bound(adj_list.begin() + row_offsets[u], adj_list.begin() + row_offsets[u + 1], w) - adj_list.begin();
            int end = std::upper_bound(adj_list.begin() + row_offsets[u], adj_list.begin() + row_offsets[u + 1], w) - adj_list.begin();
            common_neighbours = end - start;
            total_triangles += common_neighbours * (n - common_neighbours);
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
