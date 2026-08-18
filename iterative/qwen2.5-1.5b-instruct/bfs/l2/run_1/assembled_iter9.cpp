#include <omp.h>
#include <iostream>

// Function to perform BFS using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    // Set distance of source node as 0
    dist[source] = 0;

    #pragma omp parallel num_threads(4)
    {
        int thread_id = omp_get_thread_num();
        int start_index = row_offsets[thread_id];
        int end_index = row_offsets[thread_id + 1];

        while (start_index != end_index) {
            int index = start_index++;
            int value = col_indices[index];

            // Check if the neighbor is within bounds
            if (value >= 0 && value <= n) {
                // Update distance if it's reachable
                if (dist[value] == -1 || dist[value] > dist[source] + 1) {
                    dist[value] = dist[source] + 1;
                    // Add to the next frontier
                    #pragma omp critical
                    {
                        if (thread_id == 0) {
                            next_frontier.push_back(value);
                        }
                    }
                }
            }
        }
    }

    // Barrier to ensure all threads have finished processing
    #pragma omp barrier

    // Print results
    std::cout << "Distances from source:" << std::endl;
    for (int i = 0; i <= n; ++i) {
        std::cout << "Vertex " << i << ": Distance " << dist[i] << std::endl;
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
