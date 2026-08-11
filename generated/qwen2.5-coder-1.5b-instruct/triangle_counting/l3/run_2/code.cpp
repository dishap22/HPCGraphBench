#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;

    // Parallelize the outer loop over vertices
#pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        // Find the first neighbor of u that is greater than u
        int i = 0;
        while (i < row_offsets[u] && col_indices[row_offsets[u]] <= u) {
            ++i;
        }

        // Find the first neighbor of v that is greater than v
        int j = 0;
        while (j < row_offsets[u + 1] && col_indices[row_offsets[u + 1]] <= u) {
            ++j;
        }

        // Merge-style intersection of the two sorted neighbor lists
        while (i < row_offsets[u] && j < row_offsets[u + 1]) {
            int a = col_indices[row_offsets[u] + i];
            int b = col_indices[row_offsets[u + 1] + j];

            if (a == b) {
                count += 1;
                ++i;
                ++j;
            } else if (a < b) {
                ++i;
            } else {
                ++j;
            }
        }
    }

    return count;
}