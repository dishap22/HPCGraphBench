#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 100;
    std::vector<int> current_level(MAX_LEVEL), next_level(MAX_LEVEL);

    // Initialize level 0 with the source node
    current_level[0] = source;

    while (!std::all_of(current_level.begin(), current_level.end(), [](int x){ return x != -1; })) {
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < current_level.size(); ++i) {
            int u = current_level[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (v == -1 || dist[v] >= 0) continue;
                dist[v] = dist[u] + 1;
                next_level.push_back(v);
            }
        }

        // Barrier ensures all threads have finished processing this level
        #pragma omp barrier

        std::swap(current_level, next_level);
        next_level.clear();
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
