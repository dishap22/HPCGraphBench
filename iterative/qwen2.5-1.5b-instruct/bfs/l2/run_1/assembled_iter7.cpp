#include <iostream>
#include <vector>

using namespace std;

// Function to perform BFS using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize data structures
    vector<vector<int>> frontier;
    vector<bool> visited(n + 1, false);

    // Start BFS from the given source
    queue<int> q;
    q.push(source);
    visited[source] = true;
    dist[source] = 0;

    // Process nodes until the queue is empty
    while (!q.empty()) {
        int front = q.front();
        q.pop();

        // Add all neighbors of the current node to the frontier
        for (int i = row_offsets[front]; i < row_offsets[front + 1]; ++i) {
            int neighbor = col_indices[i];
            if (!visited[neighbor]) {
                q.push(neighbor);
                visited[neighbor] = true;
                dist[neighbor] = dist[front] + 1;
            }
        }

        // Remove the current node from the frontier
        frontier.clear();
        for (int i = row_offsets[front]; i < row_offsets[front + 1]; ++i) {
            int neighbor = col_indices[i];
            if (!visited[neighbor]) {
                frontier.push_back(neighbor);
            }
        }
    }
}

// Example usage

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
