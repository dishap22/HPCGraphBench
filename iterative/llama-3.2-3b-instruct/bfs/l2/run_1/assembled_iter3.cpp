void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    int* frontier = new int[n];
    int* next_frontier = new int[n];
    int* visited = new int[n];
    int* queue = new int[n];
    int front = 0, rear = 0;
    int level = 0;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        frontier[i] = -1;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        frontier[i] = -1;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        queue[i] = -1;
    }

    queue[rear++] = source;
    frontier[source] = 0;
    visited[source] = 1;

    #pragma omp barrier

    while (front < rear) {
        int u = queue[front++];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (!visited[v]) {
                queue[rear++] = v;
                frontier[v] = frontier[u] + 1;
                visited[v] = 1;
            }
        }
        #pragma omp barrier
        level++;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = frontier[i];
    }

    delete[] frontier;
    delete[] next_frontier;
    delete[] visited;
    delete[] queue;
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
