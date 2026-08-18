#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> next_frontier;
    std::vector<bool> visited(n, false);

    // Initialize the source vertex
    dist[source] = 0;
    visited[source] = true;

    // Add the source vertex to the next frontier
    next_frontier.push_back(source);

    while (!next_frontier.empty()) {
        // Process all vertices in the current frontier
        #pragma omp parallel for
        for (int i = 0; i < next_frontier.size(); ++i) {
            int curr_vertex = next_frontier[i];

            // Explore all neighbors of the current vertex
            for (int j = row_offsets[curr_vertex]; j < row_offsets[curr_vertex + 1]; ++j) {
                int neighbor = col_indices[j];
                if (!visited[neighbor]) {
                    dist[neighbor] = dist[curr_vertex] + 1;
                    visited[neighbor] = true;
                    next_frontier.push_back(neighbor);
                }
            }
        }

        // Barrier to wait for all threads to finish processing the current frontier
        #pragma omp barrier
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
