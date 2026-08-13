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
