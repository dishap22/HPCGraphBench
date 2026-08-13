#include <omp.h>
#include <algorithm>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> inv_offsets(row_offsets, row_offsets + n + 1);
    std::sort(inv_offsets.begin(), inv_offsets.end());

    long long num_triangles = 0;

    #pragma omp parallel for reduction(+:num_triangles)
    for (int v = 0; v < n; ++v) {
        int start = row_offsets[v];
        int end = row_offsets[v + 1];

        for (int i = start; i < end; ++i) {
            int u = col_indices[i];

            if (u > v) {
                int j = std::upper_bound(inv_offsets.begin() + start, inv_offsets.begin() + end, u) - inv_offsets.begin();
                int k = std::binary_search(inv_offsets.begin() + start, inv_offsets.begin() + end, v);

                if (k && j < end) {
                    num_triangles += std::min(u, j) - start + 1;
                }
            }
        }
    }

    return num_triangles;
}