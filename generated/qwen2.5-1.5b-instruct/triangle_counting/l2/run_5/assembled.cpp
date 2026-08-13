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
