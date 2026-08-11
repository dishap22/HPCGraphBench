#include <iostream>
#include <vector>
#include <queue>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier;
    std::vector<bool> visited(n, false);
    std::vector<int> next_frontier;

    // Initialize the current frontier with the source vertex
    frontier.push_back(source);
    visited[source] = true;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        if (visited[i]) continue;

        // Add all unvisited neighbours of the current frontier to the next frontier
        int offset = row_offsets[i];
        for (int j = offset; j < row_offsets[i + 1]; j++) {
            int neighbour = col_indices[j];
            if (!visited[neighbour]) {
                frontier.push_back(neighbour);
                visited[neighbour] = true;
            }
        }
    }

    #pragma omp barrier

    // Process the current frontier
    for (int v : frontier) {
        #pragma omp parallel for
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                dist[neighbour] = dist[v] + 1;
                visited[neighbour] = true;
            }
        }
    }

    #pragma omp barrier

    // Advance the next frontier
    while (!frontier.empty()) {
        int v = frontier.front();
        frontier.erase(frontier.begin());
        #pragma omp parallel for
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; i++) {
            int neighbour = col_indices[i];
            if (!visited[neighbour]) {
                frontier.push_back(neighbour);
                visited[neighbour] = true;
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
