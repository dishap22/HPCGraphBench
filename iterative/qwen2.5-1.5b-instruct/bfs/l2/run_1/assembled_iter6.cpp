#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    int num_threads = omp_get_max_threads();
    std::vector<int> current_frontier(n + 1), next_frontier(n + 1);

    // Initialize distances
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    dist[source] = 0;

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i <= n; ++i) {
        if (dist[i] == -1 && current_frontier[i] > 0) {
            while (!current_frontier[i].empty()) {
                int u = *current_frontier[i].begin();
                current_frontier[i].erase(current_frontier[i].begin());
                for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                    int v = col_indices[j];
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        next_frontier[v]++;
                    }
                }
            }
        }
    }

    // Barrier to ensure all threads have finished processing the current frontier
    #pragma omp barrier

    // Update next frontier after processing the current one
    for (int i = 0; i <= n; ++i) {
        if (dist[i] != -1) {
            next_frontier[dist[i]]++;
        }
    }
}

// ======================================================================
// DRIVER HARNESS (auto-generated — do not edit)
// ======================================================================

// ============================================================================
// BFS Driver Harness
// ============================================================================
// This file is appended to the generated bfs() function to create a
// compilable program.  It reads a CSR graph from stdin, calls bfs(),
// and prints the dist[] array to stdout.
//
// Input format (stdin):
//   n m source
//   row_offsets[0] row_offsets[1] ... row_offsets[n]
//   col_indices[0] col_indices[1] ... col_indices[m-1]
//
// Output format (stdout):
//   dist[0] dist[1] ... dist[n-1]
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <vector>


int main() {
    int n, m, source;
    if (scanf("%d %d %d", &n, &m, &source) != 3) {
        fprintf(stderr, "ERROR: failed to read n, m, source\n");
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

    std::vector<int> dist(n, -1);
    bfs(n, row_offsets.data(), col_indices.data(), source, dist.data());

    for (int i = 0; i < n; i++) {
        if (i > 0) printf(" ");
        printf("%d", dist[i]);
    }
    printf("\n");

    return 0;
}
