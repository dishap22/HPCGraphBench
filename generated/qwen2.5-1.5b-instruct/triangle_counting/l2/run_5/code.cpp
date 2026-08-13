#include <omp.h>
#include <algorithm>

// Function to find the intersection of two sorted ranges
std::vector<int> intersect_sorted(std::vector<int>& vec1, std::vector<int>& vec2) {
    size_t i = 0;
    while (i < vec1.size() && i < vec2.size()) {
        if (vec1[i] == vec2[i]) return std::vector<int>({vec1[i]});
        else if (vec1[i] < vec2[i]) ++i;
        else --i;
    }
    return std::vector<int>();
}

// Parallelized function to count triangles in an undirected graph
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long total_triangles = 0;
    int num_threads = omp_get_max_threads();

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        std::vector<int> neighbors_u(row_offsets[u + 1] - row_offsets[u]);
        std::copy(col_indices + row_offsets[u], col_indices + row_offsets[u + 1], neighbors_u.begin());

        for (int v : neighbors_u) {
            if (v > u) {
                std::vector<int> neighbors_v(row_offsets[v + 1] - row_offsets[v]);
                std::copy(col_indices + row_offsets[v], col_indices + row_offsets[v + 1], neighbors_v.begin());

                auto common_neighbors_it = std::set_intersection(neighbors_u.begin(), neighbors_u.end(),
                                                                 neighbors_v.begin(), neighbors_v.end(),
                                                                 std::inserter(common_neighbors, common_neighbors.begin()));

                for (auto it = common_neighbors.begin(); it != common_neighbors.end(); ++it) {
                    total_triangles += 3 * (u - *it); // Counting triangles involving u, v, and any common neighbor
                }
            }
        }
    }

    return total_triangles;
}