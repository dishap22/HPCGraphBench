#include <omp.h>
#include <algorithm>

// Function to find the intersection of two sorted ranges
std::vector<int> find_intersection(const std::vector<int>& vec1, const std::vector<int>& vec2) {
    std::vector<int> result;
    size_t i = 0, j = 0;
    while (i < vec1.size() && j < vec2.size()) {
        if (vec1[i] == vec2[j]) {
            result.push_back(vec1[i]);
            ++i;
            ++j;
        } else if (vec1[i] < vec2[j]) {
            ++i;
        } else {
            ++j;
        }
    }
    return result;
}

// Parallelized function to count triangles
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the total number of triangles
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        auto& neighbors_u = col_indices + row_offsets[u];
        auto end_u = neighbors_u + row_offsets[u + 1];

        for (; neighbors_u != end_u; ++neighbors_u) {
            int v = *neighbors_u;
            if (v > u) {
                auto& neighbors_v = col_indices + row_offsets[v];
                auto end_v = neighbors_v + row_offsets[v + 1];

                for (; neighbors_v != end_v; ++neighbors_v) {
                    int w = *neighbors_v;
                    if (w > v) {
                        auto common_neighbors = find_intersection(neighbors_u, neighbors_v);

                        // Count the number of common neighbors between u and v
                        long long num_common_neighbors = std::min(common_neighbors.size(), static_cast<long long>(common_neighbors.size()));

                        // Add the contribution of this triple to the total
                        total_triangles += num_common_neighbors * (num_common_neighbors - 1) / 2;
                    }
                }
            }
        }
    }

    return total_triangles;
}