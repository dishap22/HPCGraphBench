#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int* neighbours = col_indices + row_offsets[u];
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            int* neighbours_v = col_indices + row_offsets[v];
            int i = lower_bound(neighbours, neighbours + row_offsets[u], neighbours_v[0]) - neighbours;
            int j = lower_bound(neighbours_v, neighbours_v + row_offsets[v], neighbours[0]) - neighbours_v;
            while (i < row_offsets[u] && j < row_offsets[v]) {
                if (neighbours[i] == neighbours_v[j]) {
                    #pragma omp atomic
                    count++;
                    i++;
                    j++;
                } else if (neighbours[i] < neighbours_v[j]) {
                    i++;
                } else {
                    j++;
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
