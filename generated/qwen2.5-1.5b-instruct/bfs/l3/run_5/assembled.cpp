#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();

    // Initialize distance array with -1 and set distance of source node to 0.
    std::fill(dist, dist + n + 1, -1);
    dist[source] = 0;

    // Create an empty global shared collection for the frontier.
    std::vector<int> frontier(n + 2, 0);

    // Parallel loop over threads.
    for (int i = 0; i < num_threads; ++i) {
        int start = i * (n + 2) / num_threads;
        int end = (i + 1) * (n + 2) / num_threads;

        // Local frontier for each thread.
        std::vector<int> local_frontier(end - start);

        // Parallel loop over elements in the local frontier.
        #pragma omp parallel for private(local_frontier[i]) reduction(+:local_frontier)
        for (int j = start; j < end; ++j) {
            int u = row_offsets[j];

            // For each neighbor of u.
            for (int k = u; k < u + col_indices[j]; ++k) {
                int v = col_indices[j];

                // If the distance to v is still -1, mark it as visited.
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;

                    // Add v to the local frontier.
                    local_frontier.push_back(v);
                }
            }
        }

        // Append the local frontier to the global shared frontier.
        #pragma omp atomic capture
        for (auto& x : local_frontier) {
            frontier[x]++;
        }
    }

    // Merge the frontiers from all threads.
    for (int i = 0; i < n + 2; ++i) {
        frontier[i] += frontier[i + 1];
    }

    // Finalize the distance array.
    for (int i = 0; i <= n; ++i) {
        dist[i] = frontier[i];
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
