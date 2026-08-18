#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_count = 0;

    #pragma omp parallel for reduction(+:total_count)
    for (int i = 0; i < n; ++i) {
        std::vector<int> common_neighbors;
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            if (col_indices[j] > i) {
                common_neighbors.push_back(col_indices[j]);
            }
        }

        for (int k = i + 1; k < n; ++k) {
            if (col_indices[k] > k) {
                std::vector<int> common_neighbors_k = common_neighbors;
                std::sort(common_neighbors_k.begin(), common_neighbors_k.end());
                auto it = std::set_intersection(common_neighbors.begin(), common_neighbors.end(),
                                               common_neighbors_k.begin(), common_neighbors_k.end(),
                                               std::back_inserter(common_neighbors));
                total_count += static_cast<long long>(it - common_neighbors.begin());
            }
        }
    }

    return total_count;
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
