#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> adj_list(n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            adj_list[i]++;
        }
    }

    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int i = 0; i < n; i++) {
        int u_neighbors = adj_list[i];
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            int v = col_indices[j];
            if (v > i) {
                int common_neighbors = 0;
                int left = row_offsets[i];
                int right = row_offsets[v];
                while (left < row_offsets[i + 1] && right < row_offsets[v + 1]) {
                    if (col_indices[left] < col_indices[right]) {
                        common_neighbors += std::upper_bound(col_indices + left, col_indices + row_offsets[i + 1], col_indices[left]) - col_indices;
                        left++;
                    } else if (col_indices[left] > col_indices[right]) {
                        common_neighbors += std::upper_bound(col_indices + right, col_indices + row_offsets[v + 1], col_indices[left]) - col_indices;
                        right++;
                    } else {
                        common_neighbors += std::upper_bound(col_indices + left, col_indices + right, col_indices[left]) - col_indices;
                        left++;
                        right++;
                    }
                }
                total_triangles += common_neighbors * (u_neighbors - common_neighbors) / 2;
            }
        }
    }
    return total_triangles;
}