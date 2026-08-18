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
        // Get the start and end indices of the current vertex's neighbors
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Extract the neighbors of the current vertex
        std::vector<int> neighbors(col_indices + start, col_indices + end);

        // Sort the neighbors
        std::sort(neighbors.begin(), neighbors.end());

        // Iterate over the neighbors and count triangles with the current vertex
        for (int j = i + 1; j < n; ++j) {
            // Get the start and end indices of the next vertex's neighbors
            int start2 = row_offsets[j];
            int end2 = row_offsets[j + 1];

            // Extract the neighbors of the next vertex
            std::vector<int> neighbors2(col_indices + start2, col_indices + end2);

            // Sort the neighbors
            std::sort(neighbors2.begin(), neighbors2.end());

            // Find the intersection of the two neighbor sets
            std::vector<int> common_neighbors = intersect(neighbors, neighbors2);

            // Count the number of common neighbors
            total_count += static_cast<long long>(common_neighbors.size());
        }
    }

    return total_count;
}

// ======================================================================
// DRIVER HARNESS (auto-generated — do not edit)
// ======================================================================

// ============================================================================
// Triangle Counting Driver Harness
// ============================================================================
// This file is appended to the generated count_triangles() function to
// create a compilable program.  It reads a CSR graph from stdin, calls
// count_triangles(), and prints the triangle count to stdout.
//
// Input format (stdin):
//   n m
//   row_offsets[0] row_offsets[1] ... row_offsets[n]
//   col_indices[0] col_indices[1] ... col_indices[m-1]
//
// Output format (stdout):
//   <count>
// ============================================================================

#include <cstdio>
#include <cstdlib>
#include <vector>


int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        fprintf(stderr, "ERROR: failed to read n, m\n");
        return 1;
    }

    std::vector<int> row_offsets(n + 1);
    for (int i = 0; i <= n; i++) {
        if (scanf("%d", &row_offsets[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read row_offsets[%d]\n", i);
            return 1;
        }
    }

    std::vector<int> col_indices(m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &col_indices[i]) != 1) {
            fprintf(stderr, "ERROR: failed to read col_indices[%d]\n", i);
            return 1;
        }
    }

    long long count = count_triangles(n, row_offsets.data(), col_indices.data());
    printf("%lld\n", count);

    return 0;
}
