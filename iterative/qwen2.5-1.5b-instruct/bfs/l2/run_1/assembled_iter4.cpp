#include <omp.h>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 100;
    int level[MAX_LEVEL];
    std::fill(level, level + MAX_LEVEL, -1);

    // Initialize level 0 with the source node
    level[0] = source;

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < MAX_LEVEL && level[i] >= 0; ++i) {
        int current_level_size = 0;
        for (int j = level[i]; j < row_offsets[i + 1]; ++j) {
            int neighbor = col_indices[j];
            if (neighbor != source && dist[neighbor] == -1) {
                dist[neighbor] = i + 1;
                level[current_level_size++] = neighbor;
            }
        }

        // Barrier to ensure all threads have finished processing this level before moving to the next one
        #pragma omp barrier

        // Update the next level
        for (int k = 0; k < current_level_size; ++k) {
            level[k] = -1;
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
