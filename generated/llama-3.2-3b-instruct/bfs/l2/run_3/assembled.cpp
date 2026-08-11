#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    // Initialize current frontier
    std::vector<int> frontier;
    frontier.push_back(source);

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        int v = frontier[i % omp_get_max_threads()];
        int offset = row_offsets[v];
        int next_offset = row_offsets[v + 1];

        for (int j = offset; j < next_offset; j++) {
            int u = col_indices[j];

            if (dist[u] == -1) {
                dist[u] = dist[v] + 1;
                q.push(u);
                frontier.push_back(u);
            }
        }
    }

    // Advance next frontier
    #pragma omp barrier
    for (int i = 0; i < n; i++) {
        int v = frontier[i % omp_get_max_threads()];
        int offset = row_offsets[v];
        int next_offset = row_offsets[v + 1];

        for (int j = offset; j < next_offset; j++) {
            int u = col_indices[j];

            if (dist[u] == dist[v] + 1) {
                frontier.push_back(u);
            }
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
