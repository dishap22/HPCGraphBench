#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances and frontier
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;
    std::vector<int> frontier;
    frontier.push_back(source);
    int level = 0;

    #pragma omp parallel for
    {
        #pragma omp for schedule(static, 1)
        {
            std::vector<int> local_next_frontier;
            #pragma omp for schedule(static, 1)
            {
                for (int u : frontier) {
                    for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                        int v = col_indices[i];
                        if (dist[v] == -1) {
                            #pragma omp critical
                            {
                                dist[v] = level + 1;
                            }
                            local_next_frontier.push_back(v);
                        }
                    }
                }
            }
            #pragma omp critical
            {
                frontier = local_next_frontier;
            }
        }
        level++;
    }

    #pragma omp critical
    {
        for (int u : frontier) {
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                int v = col_indices[i];
                if (dist[v] == -1) {
                    dist[v] = level + 1;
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
