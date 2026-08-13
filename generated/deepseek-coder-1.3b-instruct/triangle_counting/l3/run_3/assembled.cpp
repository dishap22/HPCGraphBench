#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbours(2 * n);
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int i = start; i < end; ++i) {
            neighbours[u] = col_indices[i];
        }
    }

    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int i = start + 1; i < end; ++i) {
            int v = col_indices[i];
            if (v > u) {
                int i = std::lower_bound(neighbours.begin() + row_offsets[u], neighbours.begin() + row_offsets[u + 1], col_indices[i]) - neighbours.begin();
                int j = std::lower_bound(neighbours.begin() + row_offsets[v], neighbours.begin() + row_offsets[v + 1], col_indices[i]) - neighbours.begin();
                int a = neighbours[i];
                int b = neighbours[j];
                while (i < row_offsets[u + 1] && j < row_offsets[v + 1]) {
                    if (a == b) {
                        ++count;
                        ++i;
                        ++j;
                    } else if (a < b) {
                        ++i;
                    } else {
                        ++j;
                    }
                    a = neighbours[i];
                    b = neighbours[j];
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
