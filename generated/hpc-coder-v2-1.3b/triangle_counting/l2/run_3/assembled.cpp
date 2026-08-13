#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int v = 0; v < n; v++) {
        int start = row_offsets[v];
        int end = row_offsets[v + 1];
        for (int i = start; i < end; i++) {
            int u = col_indices[i];
            int start_u = row_offsets[u];
            int end_u = row_offsets[u + 1];
            for (int j = start_u; j < end_u; j++) {
                int w = col_indices[j];
                if (w > v) {
                    int start_w = row_offsets[w];
                    int end_w = row_offsets[w + 1];
                    int common_neighbors = 0;
                    int i_start = max(start, start_u);
                    int i_end = min(end, end_u);
                    int j_start = max(start_u, start);
                    int j_end = min(end_u, end);
                    for (int k = i_start; k < i_end; k++) {
                        if (binary_search(col_indices + j_start, col_indices + j_end, col_indices[k])) {
                            common_neighbors++;
                        }
                    }
                    total_triangles += common_neighbors * (common_neighbors - 1) * (common_neighbors - 2) / 6;
                }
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
