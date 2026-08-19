#include <iostream>
#include <vector>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    std::vector<std::vector<int>> neighbors(n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; row_offsets[i + 1] - row_offsets[i]; j++) {
            neighbors[i].push_back(col_indices[j]);
        }
    }

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; u++) {
        std::vector<int> v_neighbors;
        for (int v : neighbors[u]) {
            if (v > u) {
                v_neighbors.push_back(v);
            }
        }
        std::sort(v_neighbors.begin(), v_neighbors.end());
        for (int v : v_neighbors) {
            std::vector<int> common_neighbors;
            for (int w : neighbors[v]) {
                if (std::find(neighbors[u].begin(), neighbors[u].end(), w) != neighbors[u].end()) {
                    common_neighbors.push_back(w);
                }
            }
            std::sort(common_neighbors.begin(), common_neighbors.end());
            int left = 0, right = common_neighbors.size();
            while (left < right) {
                int i = left + (right - left) / 2;
                int j = i;
                while (j < right && common_neighbors[i] == common_neighbors[j]) {
                    j++;
                }
                if (j - i == 2) {
                    total_triangles += (long long) i;
                    left = j;
                } else {
                    right = i;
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
