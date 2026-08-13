#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        std::vector<int> neighbours_u(row_offsets[u + 1] - row_offsets[u]);
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
            neighbours_u[i - row_offsets[u]] = col_indices[i];
        }
        std::sort(neighbours_u.begin(), neighbours_u.end());

        std::vector<int> neighbours_v(row_offsets[v + 1] - row_offsets[v]);
        for (int i = row_offsets[v]; i < row_offsets[v + 1]; ++i) {
            neighbours_v[i - row_offsets[v]] = col_indices[i];
        }
        std::sort(neighbours_v.begin(), neighbours_v.end());

        int i = 0, j = 0;
        while (i < neighbours_u.size() && j < neighbours_v.size()) {
            int a = neighbours_u[i], b = neighbours_v[j];
            if (a == b) {
                count += 1;
                i++;
                j++;
            } else if (a < b) {
                i++;
            } else {
                j++;
            }
        }
    }
    return count;
}