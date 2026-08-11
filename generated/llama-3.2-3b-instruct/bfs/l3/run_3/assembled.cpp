#include <iostream>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1 for all vertices
    #pragma omp parallel for
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }

    // Set distance of source vertex to 0
    dist[source] = 0;

    // Create a queue and enqueue the source vertex
    int queue_size = 1;
    int* queue = new int[queue_size];
    queue[0] = source;

    // Mark the source vertex as visited
    dist[source] = 0;

    #pragma omp parallel for
    for (int i = 0; i < queue_size; i++) {
        int u = queue[i];

        // Dequeue the vertex
        #pragma omp critical
        {
            if (i < queue_size - 1) {
                queue_size++;
                queue[queue_size - 1] = queue[i + 1];
            }
        }

        // Enqueue all unvisited neighbors of u
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                #pragma omp critical
                {
                    queue_size++;
                    queue[queue_size - 1] = v;
                }
            }
        }
    }

    delete[] queue;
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
