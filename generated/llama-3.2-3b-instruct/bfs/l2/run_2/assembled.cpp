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
        // Create a vector to store the next frontier
        std::vector<int> next_frontier;

        #pragma omp barrier

        // Process each vertex in the current frontier
        for (int vertex : current_frontier) {
            // Get the range of indices for the current vertex
            int start = row_offsets[vertex];
            int end = row_offsets[vertex + 1];

            // Explore each neighbour of the current vertex
            for (int j = start; j < end; j++) {
                int neighbour = col_indices[j];
                // Check if the neighbour has not been visited yet
                if (dist[neighbour] == -1) {
                    // Update the distance of the neighbour
                    dist[neighbour] = dist[vertex] + 1;
                    next_frontier.push_back(neighbour);
                }
            }
        }

        // Update the current frontier and next frontier
        current_frontier = next_frontier;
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
