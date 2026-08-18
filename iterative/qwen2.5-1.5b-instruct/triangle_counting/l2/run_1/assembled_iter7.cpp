#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    vector<vector<int>> adj(n + 1); // Adjacency list representation

    // Build adjacency list
    for (int i = 0; i < n; ++i) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            adj[col_indices[j]].push_back(i);
        }
    }

    long long total_triangles = 0;

    // Parallel loop with OpenMP
    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        sort(adj[u].begin(), adj[u].end()); // Sort neighbor list
        for (int v : adj[u]) {
            if (v > u) {
                auto it_v = upper_bound(adj[v].begin(), adj[v].end(), u);
                int k = lower_bound(adj[u].begin(), adj[u].end(), *it_v) - adj[u].begin();
                auto it_w = upper_bound(adj[w].begin(), adj[w].end(), v);
                int l = lower_bound(adj[v].begin(), adj[v].end(), *it_w) - adj[v].begin();

                if (k < l && find(adj[u].begin() + k, adj[u].end(), *it_w) != adj[u].end()) {
                    total_triangles++;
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
