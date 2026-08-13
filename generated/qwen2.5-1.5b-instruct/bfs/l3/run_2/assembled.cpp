#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> next_frontier(num_threads);

    // Initialize distances and start BFS from the source
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Main loop for BFS
    for (int level = 0; !frontier.empty(); ++level) {
        int current_level_size = frontier.size();

        // Parallel for loop over threads
        #pragma omp parallel for schedule(dynamic)
        for (int tid = 0; tid < num_threads; ++tid) {
            int current_thread_index = tid * current_level_size / num_threads;

            // Collect neighbors of the current node in the current thread's private list
            for (int j = current_thread_index; j < current_thread_index + current_level_size; ++j) {
                int u = frontier[j];

                // Check if the distance to the neighbor has not been updated yet
                if (dist[col_indices[u]] == -1) {
                    dist[col_indices[u]] = level + 1;

                    // Add the neighbor to the private list for the current thread
                    frontier.push_back(col_indices[u]);
                }
            }
        }

        // Merge the private lists of all threads into the global next_frontier
        for (int tid = 0; tid < num_threads; ++tid) {
            int current_thread_index = tid * current_level_size / num_threads;
            int next_thread_index = (tid + 1) * current_level_size / num_threads;

            for (int j = current_thread_index; j < next_thread_index; ++j) {
                int u = frontier[j];

                // If the neighbor was added before, skip it
                if (dist[col_indices[u]] != -1) continue;

                // Add the neighbor to the global next_frontier
                next_frontier[tid].push_back(col_indices[u]);
            }
        }

        // Update the frontier with the merged results
        frontier.swap(next_frontier[0]);

        // Increment the level counter
        level++;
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
