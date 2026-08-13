#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> local_next_frontiers(num_threads);
    std::vector<bool> updates(num_threads, false);

    // Initialize distances and start BFS from the source
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Main loop
    int level = 0;
    while (!std::all_of(frontier.begin(), frontier.end(), [](bool b){ return !b; })) {
        int next_level_size = 0;
        for (int tid = 0; tid < num_threads; ++tid) {
            if (frontier[tid]) {
                ++next_level_size;
            }
        }

        // Parallel for loop over threads
        #pragma omp parallel for schedule(static)
        for (int tid = 0; tid < num_threads; ++tid) {
            bool has_updates = false;
            int current_level_size = 0;
            for (int j = 0; j < row_offsets[tid + 1]; ++j) {
                int u = col_indices[j];
                if (dist[u] == -1 && !updates[tid]) {
                    dist[u] = level + 1;
                    has_updates = true;
                    current_level_size++;
                }
            }
            if (has_updates) {
                local_next_frontiers[tid].resize(current_level_size);
                for (int k = 0; k < current_level_size; ++k) {
                    local_next_frontiers[tid][k] = frontier[k];
                }
            } else {
                local_next_frontiers[tid].clear();
            }
        }

        // Merge local discoveries into global frontier
        for (int tid = 0; tid < num_threads; ++tid) {
            if (!local_next_frontiers[tid].empty()) {
                frontier.insert(frontier.end(), local_next_frontiers[tid].begin(), local_next_frontiers[tid].end());
            }
        }

        // Move to the next level
        frontier.erase(std::remove_if(frontier.begin(), frontier.end(), [](bool b){ return !b; }), frontier.end());
        level += 1;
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
