#include <omp.h>
#include <vector>
#include <algorithm>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbors(2 * n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            neighbors[i] = col_indices[j];
        }
    }

    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            int i = std::upper_bound(neighbors.begin() + row_offsets[u], neighbors.begin() + row_offsets[u + 1], col_indices[v]) - neighbors.begin();
            int j = std::upper_bound(neighbors.begin() + row_offsets[v], neighbors.begin() + row_offsets[v + 1], col_indices[u]) - neighbors.begin();
            while (i < row_offsets[u + 1] && j < row_offsets[v + 1]) {
                if (neighbors[i] == neighbors[j]) {
                    count++;
                    i++;
                    j++;
                } else if (neighbors[i] < neighbors[j]) {
                    i++;
                } else {
                    j++;
                }
            }
        }
    }

    return count;
}