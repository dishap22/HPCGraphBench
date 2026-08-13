#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 20;
    std::vector<int> level(MAX_LEVEL); // Level number of this node

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n + 1; ++i) {
        level[i] = -1; // Unreachable nodes start with -1
    }

    level[source] = 0;

    while (!std::all_of(level.begin(), level.end(), [](int x){ return x == -1; })) { // While there are still unvisited nodes
        int cur_level_size = std::distance(level.begin(), std::find(level.begin(), level.end(), -1)); // Number of nodes at current level
        int next_level_size = 0; // Number of nodes at next level

        #pragma omp parallel for reduction(+:next_level_size)
        for (int i = 0; i < cur_level_size; ++i) {
            int u = level[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (level[v] == -1) { // If v hasn't been visited yet
                    level[v] = level[u] + 1; // Set its level as one higher than u's
                    next_level_size++; // Increment size of next level
                }
            }
        }

        #pragma omp critical
        {
            std::swap(level, level + next_level_size); // Move all nodes up one level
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
