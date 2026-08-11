#include <omp.h>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize count to zero
    long long count = 0;

    // Loop over all vertices
    for (int u = 0; u < n; ++u) {
        // Sort the neighbor list of vertex u
        std::sort(col_indices + row_offsets[u], col_indices + row_offsets[u + 1]);

        // Loop over all potential neighbors of u greater than u
        for (int v = u + 1; v < n; ++v) {
            // Sort the neighbor list of vertex v
            std::sort(col_indices + row_offsets[v], col_indices + row_offsets[v + 1]);

            // Find the first common neighbor between u and v that is also greater than v
            int i = std::lower_bound(col_indices + row_offsets[u], col_indices + row_offsets[u + 1] + 1, v);

            // If there is no such neighbor, break out of the inner loop
            if (i >= row_offsets[u]) break;

            // Find the first common neighbor between u and v that is also greater than v
            int j = std::lower_bound(col_indices + row_offsets[v], col_indices + row_offsets[v + 1] + 1, u);

            // If there is no such neighbor, continue to the next iteration of the outer loop
            if (j >= row_offsets[v]) continue;

            // Count the common neighbors
            while (i < row_offsets[u] && j < row_offsets[v] && col_indices[i] != col_indices[j]) {
                if (col_indices[i] < col_indices[j]) {
                    i++;
                } else {
                    j++;
                }
            }

            // Increment the count if we found any common neighbors
            if (i < row_offsets[u] && j < row_offsets[v]) {
                count += 1;
            }
        }
    }

    // Return the final count
    return count;
}