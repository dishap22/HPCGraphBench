#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long total_triangles = 0;
    std::vector<std::vector<int>> adj_lists(n + 1);

    // Populate adjacency lists
    for (int i = 0; i <= n; ++i) {
        adj_lists[row_offsets[i]].push_back(col_indices[i]);
    }

    // Count triangles
    for (int u = 0; u < n; ++u) {
        if (adj_lists[u].size() >= 2) {
            std::sort(adj_lists[u].begin(), adj_lists[u].end());
            std::sort(adj_lists[adj_lists[u][0]].begin(), adj_lists[adj_lists[u][0]].end());

            for (int v : adj_lists[u]) {
                if (v > u && adj_lists[v].size() >= 2) {
                    std::sort(adj_lists[v].begin(), adj_lists[v].end());
                    std::sort(adj_lists[adj_lists[v][0]].begin(), adj_lists[adj_lists[v][0]].end());

                    for (int w : adj_lists[v]) {
                        if (w > v && adj_lists[w].size() >= 2) {
                            std::set_intersection(
                                adj_lists[u].begin(), adj_lists[u].end(),
                                adj_lists[v].begin(), adj_lists[v].end(),
                                std::inserter(adj_lists[w], adj_lists[w].end())
                            );
                            total_triangles += adj_lists[w].size();
                        }
                    }
                }
            }
        }
    }

    return total_triangles / 6; // Corrected division factor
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
