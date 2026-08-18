#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 10;
    std::vector<int> current_level(n + 1, -1); // Initialize with -1 indicating unreachable
    std::vector<std::vector<int>> next_level(MAX_LEVEL);

    omp_set_num_threads(4); // Set number of threads to 4

    #pragma omp parallel for schedule(dynamic)
    for (int level = 0; level < MAX_LEVEL && !std::all_of(current_level.begin(), current_level.end(), [](int x){ return x != -1; }); ++level) {
        for (int i = 0; i <= row_offsets[source]; ++i) {
            int value = col_indices[i];
            if (value >= 0 && current_level[value] == -1) { // If neighbor hasn't been visited yet
                current_level[value] = level; // Mark as visited
                next_level[level].push_back(value); // Add to next level
            }
        }

        #pragma omp critical
        {
            std::swap(current_level, next_level[level]); // Swap current and next level
        }
    }

    // Update distances
    for (int i = 0; i <= row_offsets[source]; ++i) {
        int value = col_indices[i];
        if (value >= 0 && current_level[value] != -1) {
            dist[value] = current_level[value];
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
