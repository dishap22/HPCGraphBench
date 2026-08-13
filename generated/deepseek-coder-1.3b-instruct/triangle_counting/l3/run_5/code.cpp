#include <vector>
#include <algorithm>
#include <omp.h>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbours(n);
    std::vector<int> u_neighbours(n);
    std::vector<int> v_neighbours(n);
    long long count = 0;

    #pragma omp parallel for schedule(static) reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];

        std::vector<int>().swap(u_neighbours);
        std::vector<int>().swap(v_neighbours);

        for (int v = start; v < end; ++v) {
            int i = row_offsets[u] + v;
            int j = col_indices[i];

            if (j > u) {
                u_neighbours.push_back(u);
                v_neighbours.push_back(j);
            }
        }

        std::sort(u_neighbours.begin(), u_neighbours.end());
        std::sort(v_neighbours.begin(), v_neighbours.end());

        int i = 0;
        int j = 0;
        int local_count = 0;

        while (i < u_neighbours.size() && j < v_neighbours.size()) {
            if (u_neighbours[i] == v_neighbours[j]) {
                local_count++;
                i++;
                j++;
            } else if (u_neighbours[i] < v_neighbours[j]) {
                i++;
            } else {
                j++;
            }
        }

        #pragma omp atomic
        count += local_count;
    }

    return count;
}