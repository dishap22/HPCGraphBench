#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> degree(n + 1, 0); // Degree of each vertex
    std::vector<std::vector<int>> adj_list(n + 1); // Adjacency list for each vertex

    // Populate the adjacency list from the CSR format
    for (int i = 1; i <= n; ++i) {
        int start = row_offsets[i - 1];
        int end = row_offsets[i];
        for (int j = start; j < end; ++j) {
            adj_list[i].push_back(col_indices[j]);
            degree[col_indices[j]]++;
        }
    }

    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 1; i <= n; ++i) {
        if (degree[i] >= 3) {
            for (int j = 0; j < adj_list[i].size(); ++j) {
                for (int k = j + 1; k < adj_list[i].size(); ++k) {
                    if (adj_list[i][j] == adj_list[i][k]) {
                        num_triangles += degree[adj_list[i][j]];
                    }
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
