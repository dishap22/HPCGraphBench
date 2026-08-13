#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        std::vector<int> neighbours_u(row_offsets[u + 1] - row_offsets[u]);
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            neighbours_u[i - row_offsets[u]] = col_indices[i];
        }
        std::sort(neighbours_u.begin(), neighbours_u.end());

        std::vector<int> neighbours_v(row_offsets[v + 1] - row_offsets[v]);
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; ++i) {
            neighbours_v[i - row_offsets[v]] = col_indices[i];
        }
        std::sort(neighbours_v.begin(), neighbours_v.end());

        int i = 0, j = 0;
        while (i < neighbours_u.size() && j < neighbours_v.size()) {
            int a = neighbours_u[i], b = neighbours_v[j];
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
