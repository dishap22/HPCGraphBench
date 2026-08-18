#include <iostream>
#include <vector>
#include <algorithm>

// Function to find the intersection of two sorted vectors
std::vector<int> find_intersection(const std::vector<int>& vec1, const std::vector<int>& vec2) {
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

// Parallel implementation of triangle counting using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    #pragma omp parallel for reduction(+:total_count)
    for (int i = 0; i < n; ++i) {
        // Get the range of indices for vertex i
        int start = row_offsets[i];
        int end = row_offsets[i + 1];

        // Sort the neighbor indices of vertex i
        std::sort(col_indices + start, col_indices + end);

        // Iterate over the sorted neighbor indices of vertex i
        for (int j = start; j < end - 1; ++j) {
            for (int k = j + 1; k < end; ++k) {
                // Find the intersection of the neighbor indices of vertex i and vertex j
                std::vector<int> common_neighbors = find_intersection(std::vector<int>(col_indices + start, col_indices + end), std::vector<int>(col_indices + j, col_indices + k));

                // Count the number of common neighbors
                total_count += common_neighbors.size();
            }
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
