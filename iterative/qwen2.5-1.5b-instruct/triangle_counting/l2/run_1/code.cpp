#include <omp.h>
#include <iostream>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    #pragma omp parallel for reduction(+:triangle_count)
    for (int i = 0; i < n; ++i) {
        // Find common neighbors between u and v
        std::set<int> common_neighbors;
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            if (col_indices[j] > i) {
                common_neighbors.insert(col_indices[j]);
            }
        }

        // Count triangles involving vertex i
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; ++j) {
            if (col_indices[j] > i && !common_neighbors.empty()) {
                auto it = common_neighbors.find(col_indices[j]);
                if (it != common_neighbors.end() && it->second == i) {
                    triangle_count++;
                }
            }
        }
    }

    return triangle_count;
}