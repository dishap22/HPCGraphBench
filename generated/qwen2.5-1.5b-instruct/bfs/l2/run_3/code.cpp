#include <omp.h>
#include <vector>

// Function to perform BFS using OpenMP
void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances array with -1 indicating unreachable
    std::fill(dist, dist + n, -1);

    // Set distance of source node as 0
    dist[source] = 0;

    #pragma omp parallel for default(none) shared(row_offsets, col_indices, dist) private(i)
    for (int i = 0; i <= n; ++i) {
        // Get the index of the first non-zero element in the current row
        int start = row_offsets[i];
        while (start < row_offsets[i + 1]) {
            int j = col_indices[start++];
            // If the neighbor hasn't been visited yet, mark it as visited and update its distance
            if (dist[j] == -1) {
                dist[j] = dist[i] + 1;
                #pragma omp critical
                {
                    // Add the neighbor to the next frontier
                    int next_frontier_size = omp_get_num_threads();
                    int* next_frontier = new int[next_frontier_size];
                    for (int k = 0; k < next_frontier_size; ++k) {
                        next_frontier[k] = j;
                    }
                    // Barrier to ensure all threads have finished processing this row before moving to the next one
                    #pragma omp barrier
                    // Increment the number of neighbors processed
                    next_frontier_size++;
                    // Update the row offsets
                    row_offsets[i + 1]++;
                    delete[] next_frontier;
                }
            }
        }
    }
}