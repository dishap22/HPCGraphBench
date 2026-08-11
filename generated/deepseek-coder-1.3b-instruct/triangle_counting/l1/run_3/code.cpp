#include <omp.h>
#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> row_sizes(n + 1);
    for (int i = 0; i < n; i++) {
        row_sizes[i + 1] = row_offsets[i + 1] - row_offsets[i];
    }

    long long num_triangles = 0;
    #pragma omp parallel for reduction(+:num_triangles)
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int vertex1 = col_indices[j];
            for (int k = start; k < end; k++) {
                if (k == j) continue;
                int vertex2 = col_indices[k];
                for (int l = start; l < end; l++) {
                    if (l == k || l == j) continue;
                    int vertex3 = col_indices[l];
                    if (vertex1 < vertex2 && vertex2 < vertex3) {
                        num_triangles++;
                    }
                }
            }
        }
    }

    return num_triangles;
}