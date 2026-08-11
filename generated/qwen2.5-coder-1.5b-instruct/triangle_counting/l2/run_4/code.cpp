#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

// Function to find the intersection of two sorted vectors
std::vector<int> intersect_sorted(const std::vector<int>& vec1, const std::vector<int>& vec2) {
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

// Parallel implementation of triangle counting
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        // Get the range of indices for vertex i
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Sort the neighbor indices for vertex i
        std::vector<int> neighbors(col_indices + start, col_indices + end);
        std::sort(neighbors.begin(), neighbors.end());

        // Iterate over the sorted neighbors of vertex i
        for (int j = 0; j < neighbors.size(); ++j) {
            // Find the common neighbors with neighbors[j] for vertex i
            std::vector<int> common_neighbors = intersect_sorted(neighbors, neighbors);

            // Count the number of common neighbors
            total_triangles += common_neighbors.size();
        }
    }

    return total_triangles;
}