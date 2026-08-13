#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

// Function to find the intersection of two sorted vectors
std::vector<int> intersect_sorted_vectors(const std::vector<int>& vec1, const std::vector<int>& vec2) {
    std::vector<int> result;
    auto it1 = vec1.begin();
    auto it2 = vec2.begin();

    while (it1 != vec1.end() && it2 != vec2.end()) {
        if (*it1 == *it2) {
            result.push_back(*it1);
            ++it1;
            ++it2;
        } else if (*it1 < *it2) {
            ++it1;
        } else {
            ++it2;
        }
    }

    return result;
}

// Parallel triangle counting function
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        // Get the range of indices for vertex u
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        // Sort the neighbor indices of vertex u
        std::vector<int> neighbors(col_indices + start, col_indices + end);
        std::sort(neighbors.begin(), neighbors.end());

        // Iterate over the neighbors of vertex u
        for (int i = 0; i < neighbors.size(); ++i) {
            int v = neighbors[i];
            // Check if v > u
            if (v <= u) continue;

            // Find the intersection of the neighbor list of u with the neighbor list of v
            std::vector<int> common_neighbors = intersect_sorted_vectors(neighbors, col_indices + row_offsets[v]);

            // Add the number of common neighbors to the total triangle count
            total_triangles += common_neighbors.size();
        }
    }

    return total_triangles;
}