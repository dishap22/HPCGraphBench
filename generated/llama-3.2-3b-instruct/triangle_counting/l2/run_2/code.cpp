#include <iostream>
#include <vector>
#include <numeric>

// Function to count triangles in the graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total triangle count to 0
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+: total_triangles)
    for (int u = 0; u < n; ++u) {
        // Iterate over all neighbors of vertex u
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            int v = col_indices[i];

            // Skip if v is less than or equal to u
            if (v <= u) {
                continue;
            }

            // Find the intersection of the two sorted neighbor lists
            int low = std::max(u, v);
            int high = std::min(row_offsets[v], row_offsets[u + 1]);

            #pragma omp parallel for reduction(+: total_triangles)
            for (int w = low; w < high; ++w) {
                if (w > v) {
                    // Count the common neighbors of u and v
                    int count = std::upper_bound(row_offsets[v], row_offsets[v + 1], w) - std::lower_bound(row_offsets[u], row_offsets[u + 1], w);
                    total_triangles += count;
                }
            }
        }
    }

    return total_triangles;
}