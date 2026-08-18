#include <iostream>
#include <vector>
#include <algorithm>

// Function to find the intersection of two sorted vectors
std::vector<int> intersect(const std::vector<int>& vec1, const std::vector<int>& vec2) {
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
    #pragma omp parallel for reduction(+:total_count)
    for (int i = 0; i < n; ++i) {
        // Get the range of neighbors for vertex i
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Sort the neighbor list for vertex i
        std::sort(col_indices + start, col_indices + end);

        // Iterate over the sorted neighbor list for vertex i
        for (int j = start; j < end - 1; ++j) {
            // Find the intersection of the current neighbor with its next neighbor
            std::vector<int> common_neighbors = intersect(std::vector<int>({col_indices[j]}), std::vector<int>({col_indices[j + 1]}));

            // Count the number of common neighbors
            total_count += common_neighbors.size();
        }
    }

    return total_count;
}