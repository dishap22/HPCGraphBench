#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbor_counts(n + 1, 0); // Count occurrences of each vertex as a potential first vertex of a triangle
    std::vector<std::vector<int>> adj_lists(n + 1); // Adjacency lists for each vertex

    #pragma omp parallel for schedule(static)
    for (int i = 0; i <= n; ++i) {
        neighbor_counts[row_offsets[i]]++;
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            adj_lists[col_indices[j]].push_back(i);
        }
    }

    long long triangle_count = 0;

    #pragma omp parallel for reduction(+:triangle_count)
    for (int u = 0; u <= n; ++u) {
        if (neighbor_counts[u] >= 3) {
            for (int v : adj_lists[u]) {
                if (v > u && neighbor_counts[v] >= 2) {
                    auto it_v = std::upper_bound(adj_lists[v].begin(), adj_lists[v].end(), u);
                    auto it_u = std::lower_bound(adj_lists[u].begin(), adj_lists[u].end(), v);

                    while (it_v != adj_lists[v].end() && *it_v == u) {
                        auto it_next_v = std::next(it_v);
                        while (it_u != adj_lists[u].end() && *it_u == v) {
                            auto it_next_u = std::next(it_u);

                            if (*it_next_v == *it_next_u) {
                                ++triangle_count;
                                break;
                            } else {
                                ++it_u;
                            }
                        }

                        ++it_v;
                    }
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
