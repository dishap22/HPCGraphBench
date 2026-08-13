#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        std::vector<int> u_neighbors(col_indices + row_offsets[u], col_indices + row_offsets[u + 1]);
        std::sort(u_neighbors.begin(), u_neighbors.end());

        int local_count = 0;
        for (int v = u + 1; v < n; ++v) {
            std::vector<int> v_neighbors(col_indices + row_offsets[v], col_indices + row_offsets[v + 1]);
            std::sort(v_neighbors.begin(), v_neighbors.end());

            int i = 0, j = 0;
            while (i < u_neighbors.size() && j < v_neighbors.size()) {
                int a = u_neighbors[i], b = v_neighbors[j];
                if (a == b) {
                    local_count++;
                    i++;
                    j++;
                } else if (a < b) {
                    i++;
                } else {
                    j++;
                }
            }
        }
        count += local_count;
    }
    return count;
}