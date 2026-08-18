#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<std::set<int>> neighbor_lists(n + 1);

    // Populate neighbor_lists with the indices of neighboring vertices
    for (int i = 0; i < n; ++i) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            neighbor_lists[col_indices[j]].insert(i);
        }
    }

    long long triangle_count = 0;

    // Count triangles using parallel processing
#pragma omp parallel for reduction(+ : triangle_count)
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            for (int k = j + 1; k < n; ++k) {
                if (neighbor_lists[i].find(j) != neighbor_lists[i].end() &&
                    neighbor_lists[j].find(k) != neighbor_lists[j].end() &&
                    neighbor_lists[k].find(i) != neighbor_lists[k].end()) {
                    triangle_count++;
                }
            }
        }
    }

    return triangle_count;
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
