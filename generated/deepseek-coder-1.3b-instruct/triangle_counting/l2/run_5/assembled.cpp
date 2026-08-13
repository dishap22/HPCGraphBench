#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> adj_list(n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            adj_list[i]++;
        }
    }

    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; i++) {
        int u_neighbors = adj_list[i];
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            if (v > i) {
                int common_neighbors = 0;
                int left = row_offsets[i];
                int right = row_offsets[v];
                while (left < row_offsets[i + 1] && right < row_offsets[v + 1]) {
                    if (col_indices[left] < col_indices[right]) {
                        common_neighbors += std::upper_bound(col_indices + left, col_indices + row_offsets[i + 1], col_indices[left]) - col_indices;
                        left++;
                    } else if (col_indices[left] > col_indices[right]) {
                        common_neighbors += std::upper_bound(col_indices + right, col_indices + row_offsets[v + 1], col_indices[left]) - col_indices;
                        right++;
                    } else {
                        common_neighbors += std::upper_bound(col_indices + left, col_indices + right, col_indices[left]) - col_indices;
                        left++;
                        right++;
                    }
                }
                total_triangles += common_neighbors * (u_neighbors - common_neighbors) / 2;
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
