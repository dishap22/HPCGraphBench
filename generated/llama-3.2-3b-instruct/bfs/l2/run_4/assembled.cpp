#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Create a vector to store the current frontier
    std::vector<int> current_frontier;
    current_frontier.push_back(source);

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                current_frontier.push_back(v);
                dist[v] = dist[source] + 1;
            }
        }
    }

    #pragma omp barrier

    while (!current_frontier.empty()) {
        #pragma omp parallel for
        for (int v : current_frontier) {
            int start = row_offsets[v];
            int end = row_offsets[v + 1];
            for (int j = start; j < end; j++) {
                int u = col_indices[j];
                if (dist[u] == dist[v] + 1) {
                    dist[u] = dist[v] + 1;
                    current_frontier.push_back(u);
                }
            }
        }

        #pragma omp barrier
        current_frontier.clear();
        for (int v : current_frontier) {
            current_frontier.push_back(v);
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
