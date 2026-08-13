#include <omp.h>
#include <algorithm>

// Function to count triangles in an undirected graph using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; ++i) {
        std::vector<int> neighbors_i(row_offsets[i + 1] - row_offsets[i]);

        // Sort neighbor vectors
        std::sort(neighbors_i.begin(), neighbors_i.end());

        for (int j = i + 1; j < n; ++j) {
            if (col_indices[j] > col_indices[i]) {
                std::set_intersection(col_indices + i + 1, col_indices + row_offsets[j],
                                       col_indices + i + 1, col_indices + row_offsets[j],
                                       std::back_inserter(neighbors_j));

                // Count triangles involving vertex i
                num_triangles += static_cast<long long>(neighbors_i.size()) * neighbors_j.size();

                // Remove duplicates
                auto it = std::unique(neighbors_j.begin(), neighbors_j.end());
                neighbors_j.erase(it, neighbors_j.end());
            }
        }
    }

    return num_triangles;
}