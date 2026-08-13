#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> next_frontiers(num_threads);

    // Initialize distances and start with the source node
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Main loop
    for (int level = 0; !frontier.empty(); ++level) {
        int current_level_size = frontier.size();

        // Parallel loop over threads
#pragma omp parallel for schedule(static)
        for (int i = 0; i < current_level_size; ++i) {
            int u = frontier[i];
            int next_level_size = next_frontiers[u].size();

            // Process neighbors
            for (int j = 0; j < next_level_size; ++j) {
                int v = next_frontiers[u][j];

                // Update distance if it's not already known
                if (dist[v] == -1) {
                    dist[v] = level + 1;
                    frontier.push_back(v); // Add to next frontier
                }
            }

            // Merge discoveries from this thread into the global frontier
            for (int j = 0; j < next_level_size; ++j) {
                next_frontiers[u][j] = frontier.back();
                frontier.pop_back();
            }
        }

        // Move to the next level
        frontier.resize(0);
        for (auto& f : next_frontiers) {
            frontier.insert(frontier.end(), f.begin(), f.end());
        }
        next_frontiers.clear();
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
