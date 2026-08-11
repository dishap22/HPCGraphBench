#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int i = row_offsets[u];
        int j = row_offsets[u + 1];
        std::vector<int> u_neighbors(col_indices + i, col_indices + j);
        std::sort(u_neighbors.begin(), u_neighbors.end());

        for (int v = u + 1; v < n; ++v) {
            int k = row_offsets[v];
            int l = row_offsets[v + 1];
            std::vector<int> v_neighbors(col_indices + k, col_indices + l);
            std::sort(v_neighbors.begin(), v_neighbors.end());

            int i = 0, j = 0;
            while (i < u_neighbors.size() && j < v_neighbors.size()) {
                int a = u_neighbors[i], b = v_neighbors[j];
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
    }
    return count;
}