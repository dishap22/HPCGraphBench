#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    int* neighbors = new int[n];
    for (int i = 0; i < n; i++) {
        neighbors[i] = col_indices[row_offsets[i] + 1];
    }

    #pragma omp parallel for reduction(+: count)
    for (int u = 0; u < n - 1; u++) {
        int i = row_offsets[u + 1] - row_offsets[u];
        int j = row_offsets[u + 1] - row_offsets[u];
        long long count = 0;
        for (; i < row_offsets[u + 1] - row_offsets[u] && j < row_offsets[u + 1] - row_offsets[u];) {
            int a = neighbors[u] + i;
            int b = neighbors[u + 1] + j;
            while (a < neighbors[u + 1] + i && b < neighbors[u + 1] + j) {
                if (a == b) {
                    count += 1;
                    a += 1;
                    b += 1;
                } else if (a < b) {
                    a += 1;
                } else {
                    j += 1;
                }
            }
            i += 1;
            j += 1;
        }
        #pragma omp critical
        {
            row_offsets[u + 1] += count;
        }
    }

    delete[] neighbors;
    return row_offsets[n];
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
