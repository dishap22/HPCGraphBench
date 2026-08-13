#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    #pragma omp parallel for default(none) shared(row_offsets, col_indices, dist, source)
    for (int i = 0; i <= n; ++i) {
        if (dist[i] == -1) continue;

        // Get the start index of neighbors for this vertex
        int start_idx = row_offsets[i];
        int end_idx = row_offsets[i + 1];

        // Process all neighbors within the current level
        for (int j = start_idx; j < end_idx; ++j) {
            int neighbor = col_indices[j];

            // Check if the neighbor hasn't been visited yet
            if (dist[neighbor] == -1) {
                // Update its distance and add it to the next frontier
                dist[neighbor] = dist[i] + 1;
                #pragma omp critical
                {
                    // Add the neighbor to the next frontier
                    int next_frontier_start = row_offsets[neighbor];
                    int next_frontier_end = row_offsets[neighbor + 1];
                    for (int k = next_frontier_start; k < next_frontier_end; ++k) {
                        int next_neighbor = col_indices[k];
                        row_offsets[next_neighbor]++;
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
