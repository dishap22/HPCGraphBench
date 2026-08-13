#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbours(2 * n);
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int i = start; i < end; ++i) {
            neighbours[u] = col_indices[i];
        }
    }

    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int i = start + 1; i < end; ++i) {
            int v = col_indices[i];
            if (v > u) {
                int i = std::lower_bound(neighbours.begin() + row_offsets[u], neighbours.begin() + row_offsets[u + 1], col_indices[i]) - neighbours.begin();
                int j = std::lower_bound(neighbours.begin() + row_offsets[v], neighbours.begin() + row_offsets[v + 1], col_indices[i]) - neighbours.begin();
                int a = neighbours[i];
                int b = neighbours[j];
                while (i < row_offsets[u + 1] && j < row_offsets[v + 1]) {
                    if (a == b) {
                        ++count;
                        ++i;
                        ++j;
                    } else if (a < b) {
                        ++i;
                    } else {
                        ++j;
                    }
                    a = neighbours[i];
                    b = neighbours[j];
                }
            }
        }
    }

    return count;
}