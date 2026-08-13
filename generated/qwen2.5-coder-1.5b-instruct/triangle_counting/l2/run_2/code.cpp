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

// Parallel triangle counting function using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; ++i) {
        // Get the start and end indices of the current vertex's neighbors
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Sort the neighbor indices
        std::sort(col_indices + start, col_indices + end);

        // Iterate over the neighbors and count triangles with the current vertex
        for (int j = start; j < end - 1; ++j) {
            for (int k = j + 1; k < end; ++k) {
                // Find the intersection of the current vertex's neighbors with the next neighbor
                std::vector<int> common_neighbors = intersect_sorted(std::vector<int>({col_indices[j]}), std::vector<int>({col_indices[k]}));

                // Add the number of common neighbors to the total triangle count
                total_triangles += common_neighbors.size();
            }
        }
    }

    return total_triangles;
}