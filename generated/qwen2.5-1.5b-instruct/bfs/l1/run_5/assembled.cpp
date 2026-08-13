#include <omp.h>
#include <iostream>

// Function to initialize distances array for BFS
void initDistances(int* dist, int n) {
    for (int i = 0; i <= n; ++i)
        dist[i] = -1;
}

// Parallelized breadth-first search algorithm using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
#pragma omp parallel for reduction(+:dist[source])
    for (int v = 0; v <= n; ++v) {
        if (v == source) {
            dist[v] = 0;
            continue;
        }
        bool visited[n + 1];
        memset(visited, false, sizeof(visited));

        // Mark the current node as visited
        visited[source] = true;

        #pragma omp critical
        {
            for (int j = 0; j < row_offsets[v]; ++j) {
                int u = col_indices[j];
                if (!visited[u]) {
                    dist[u] = dist[source] + 1;
                    visited[u] = true;
                }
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
