#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total number of triangles
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        int start_index = row_offsets[i];
        int end_index = row_offsets[i + 1];

        // Extract the current vertex's neighbor list
        std::vector<int> neighbors_i(col_indices + start_index, col_indices[end_index]);

        // Sort the neighbor list
        std::sort(neighbors_i.begin(), neighbors_i.end());

        // Iterate through each neighbor of vertex i
        for (int j = i + 1; j < n; ++j) {
            if (col_indices[j] > i) {
                // Extract the neighbor's neighbor list
                std::vector<int> neighbors_j(col_indices + col_indices[j], col_indices[col_indices[j] + 1]);

                // Sort the neighbor list
                std::sort(neighbors_j.begin(), neighbors_j.end());

                // Find the common neighbors between vertex i and vertex j
                auto it = std::set_intersection(neighbors_i.begin(), neighbors_i.end(),
                                                neighbors_j.begin(), neighbors_j.end(),
                                                std::back_inserter(std::vector<int>()));

                // Count the number of common neighbors
                int num_common_neighbors = it.size();

                // Add the number of common neighbors to the total triangles
                total_triangles += num_common_neighbors;
            }
        }
    }

    return total_triangles;
}