#include <iostream>

__attribute__((noinline)) long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    int* row_ptr = row_offsets;
    int* col_ptr = col_indices;

    for (int i = 0; i < n; i++) {
        int* row = row_ptr + i;
        int* end = row + row_offsets[i + 1] - row_offsets[i];
        for (int j = 0; j < row_offsets[i + 1] - row_offsets[i]; j++) {
            int col = col_ptr[j];
            for (int k = row_offsets[i]; k < row_offsets[i + 1]; k++) {
                if (row[k] == col) {
                    count += end - row + 1;
                }
            }
        }
    }

    return count / 6;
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
