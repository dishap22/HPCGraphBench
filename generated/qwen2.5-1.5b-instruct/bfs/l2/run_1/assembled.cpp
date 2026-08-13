#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node to 0
    dist[source] = 0;

    // Create an array to keep track of which nodes have already been processed
    bool* processed = new bool[n];
    std::iota(processed, processed + n, false); // Initialize all nodes as unprocessed

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; ++i) {
        if (!processed[i]) { // If the node hasn't been processed yet
            int j = i;
            while (j != -1 && !processed[j]) { // Process until we reach the end of the list or hit a processed node
                int k = row_offsets[j]; // Get the start index of this node's neighbors
                while (k < row_offsets[j + 1]) { // For each neighbor of this node
                    int neighbor = col_indices[k++];
                    if (dist[neighbor] == -1) { // If the neighbor hasn't been visited yet
                        dist[neighbor] = dist[j] + 1; // Update its distance
                        processed[neighbor] = true; // Mark it as processed
                    }
                }
                j = row_offsets[i]; // Move to the next level of processing
            }
        }
    }

    delete[] processed; // Free memory used for tracking processed nodes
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
