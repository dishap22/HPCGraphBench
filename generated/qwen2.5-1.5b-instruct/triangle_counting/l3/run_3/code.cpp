#include <omp.h>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize local count for each vertex
    long long local_count[n];
    std::fill(local_count, local_count + n, 0);

    // Parallel loop over vertices
    #pragma omp parallel for schedule(static)
    for (int u = 0; u < n; ++u) {
        int i = row_offsets[u + 1] - row_offsets[u]; // Get the size of u's neighbor list

        // Local variables for sorting
        int j;

        // Sort the neighbor lists of u and v
        std::sort(col_indices + u * 2, col_indices + u * 2 + i);
        std::sort(col_indices + u * 2 + i, col_indices + u * 2 + 2 * i);

        // Merge-style intersection to find common neighbors
        for (int v = u + 1; v < n; ++v) {
            int k = row_offsets[v + 1] - row_offsets[v];

            // Find the first common neighbor greater than v
            for (j = 0; j < k && col_indices[u * 2 + i][j] <= v; ++j);

            // If no such neighbor exists, break out of inner loop
            if (j == k) break;

            // Find the first common neighbor greater than v in v's list
            for (; j < k && col_indices[v * 2 + i][j] <= v; ++j);

            // If no such neighbor exists, continue to next iteration
            if (j == k) continue;

            // Count common neighbors and update local count
            while (j < k && col_indices[u * 2 + i][j] == col_indices[v * 2 + i][j]) {
                local_count[u]++;
                ++j;
            }
        }
    }

    // Atomic addition of local counts to global count
    #pragma omp atomic
    for (int u = 0; u < n; ++u) {
        count += local_count[u];
    }

    return count;
}