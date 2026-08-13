#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> degree(n + 1, 0); // Degree of each vertex
    std::vector<std::vector<int>> adj_list(n + 1); // Adjacency list for each vertex

    // Populate the adjacency list from the CSR format
    for (int i = 1; i <= n; ++i) {
        int start = row_offsets[i - 1];
        int end = row_offsets[i];
        for (int j = start; j < end; ++j) {
            adj_list[i].push_back(col_indices[j]);
            degree[col_indices[j]]++;
        }
    }

    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 1; i <= n; ++i) {
        if (degree[i] >= 3) {
            for (int j = 0; j < adj_list[i].size(); ++j) {
                for (int k = j + 1; k < adj_list[i].size(); ++k) {
                    if (adj_list[i][j] == adj_list[i][k]) {
                        num_triangles += degree[adj_list[i][j]];
                    }
                }
            }
        }
    }

    return num_triangles;
}