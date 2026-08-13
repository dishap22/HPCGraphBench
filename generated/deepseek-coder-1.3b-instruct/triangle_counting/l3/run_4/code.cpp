#include <omp.h>
#include <vector>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbours(col_indices, col_indices + n);
    long long count = 0;

    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int u_first = row_offsets[u];
        int u_last = row_offsets[u + 1];
        for (int v = u_first; v < u_last; ++v) {
            int i = u_first;
            int j = row_offsets[u + 1];
            int common_neighbors = 0;
            while (i < u_last && j < u_last) {
                if (neighbours[i] > neighbours[j]) {
                    common_neighbors++;
                    i++;
                    j++;
                } else if (neighbours[i] < neighbours[j]) {
                    i++;
                    j++;
                } else {
                    i++;
                    j++;
                }
            }
            #pragma omp atomic
            count += common_neighbors;
        }
    }
    return count;
}