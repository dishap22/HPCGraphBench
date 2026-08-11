#include <omp.h>
#include <iostream>

// Function to initialize distances array for all vertices
void initDistances(int* dist, int n) {
    for (int i = 0; i <= n; ++i)
        dist[i] = -1;
}

// Parallelized breadth-first search function
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array
    initDistances(dist, n);

    #pragma omp parallel for default(none) shared(row_offsets, col_indices, dist, source) private(i, j, k)
    for (int i = 0; i <= n; ++i) {
        if (dist[source] == -1 && i != source) {
            dist[source] = 0;
            break;
        }
    }

    for (int i = 0; i <= n; ++i) {
        if (dist[source] == -1 || dist[i] >= 0) continue;

        for (j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            k = col_indices[j];
            if (k > i) {
                dist[k] = dist[i] + 1;
                if (dist[k] == -1)
                    dist[k] = 0;
            }
        }
    }
}