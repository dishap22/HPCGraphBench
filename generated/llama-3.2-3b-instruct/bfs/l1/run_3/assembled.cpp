#include <iostream>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distance array with -1
    std::fill(dist, dist + n, -1);

    // Create a vector to store the queue
    std::vector<int> queue;

    // Add the source vertex to the queue
    queue.push_back(source);
    dist[source] = 0;

    // Create a flag to track if the queue is empty
    bool queue_empty = false;

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        #pragma omp task
        {
            int vertex = queue[i];
            for (int j = row_offsets[vertex]; j < row_offsets[vertex + 1]; j++) {
                int neighbor = col_indices[j];
                if (dist[neighbor] == -1) {
                    queue.push_back(neighbor);
                    dist[neighbor] = dist[vertex] + 1;
                }
            }
        }
    }

    #pragma omp task
    {
        while (!queue_empty) {
            queue_empty = true;
            for (int i = 0; i < n; i++) {
                if (dist[i] != -1) {
                    queue_empty = false;
                    break;
                }
            }
            for (int i = 0; i < n; i++) {
                if (dist[i] != -1) {
                    for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
                        int neighbor = col_indices[j];
                        if (dist[neighbor] == dist[i] + 1) {
                            queue.push_back(neighbor);
                            dist[neighbor] = dist[i] + 1;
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
