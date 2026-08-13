#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Initialize queue with source vertex
    std::queue<int> q;
    q.push(source);
    dist[source] = 0;

    // Create a flag to track if the current frontier is empty
    bool frontier_empty = false;

    #pragma omp parallel for
    for (int level = 0; level < n; level++) {
        #pragma omp barrier

        if (frontier_empty) {
            continue;
        }

        int num_vertices = row_offsets[level + 1] - row_offsets[level];
        int num_threads = omp_get_max_threads();

        #pragma omp parallel for num_threads(num_threads)
        for (int i = row_offsets[level]; i < row_offsets[level + 1]; i++) {
            int v = col_indices[i];
            if (dist[v] == -1) {
                q.push(v);
                dist[v] = level;
            }
        }

        frontier_empty = true;

        #pragma omp barrier

        #pragma omp parallel for num_threads(num_threads)
        for (int i = 0; i < num_threads; i++) {
            int v;
            #pragma omp task
            {
                while (!q.empty()) {
                    v = q.front();
                    q.pop();
                    #pragma omp critical
                    {
                        for (int j = row_offsets[v]; j < row_offsets[v + 1]; j++) {
                            int u = col_indices[j];
                            if (dist[u] == -1) {
                                dist[u] = dist[v] + 1;
                                q.push(u);
                            }
                        }
                    }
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
