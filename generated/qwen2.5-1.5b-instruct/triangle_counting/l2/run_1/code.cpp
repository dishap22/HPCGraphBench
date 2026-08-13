#include <omp.h>
#include <algorithm>

// Function to count triangles in an undirected graph represented as CSR format
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;
    int i, j;

    // Outer loop over all vertices
    #pragma omp parallel for reduction(+:num_triangles)
    for (i = 0; i < n; ++i) {
        // Inner loop over all possible pairs of neighbors for vertex i
        for (j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            int neighbor = col_indices[j];
            if (neighbor > i) {
                // Find common neighbors between i and neighbor
                auto it_neighbor = std::lower_bound(col_indices + i + 1, col_indices + row_offsets[i + 1], neighbor);
                auto it_i = std::lower_bound(col_indices + i + 1, col_indices + row_offsets[i + 1], i);

                // Count triangles involving i and neighbor
                while (it_neighbor != col_indices + row_offsets[i + 1] && *it_neighbor == neighbor) {
                    ++it_neighbor;
                    --it_i;
                    if (*it_i >= neighbor) {
                        num_triangles += 3LL * (i - *it_i);
                    }
                }

                // Count triangles involving i and itself with another neighbor
                if (i != neighbor) {
                    num_triangles += 2LL * (i - *it_i);
                }
            }
        }
    }

    return num_triangles;
}