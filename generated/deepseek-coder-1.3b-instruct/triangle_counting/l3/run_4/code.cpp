#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    std::vector<int> neighbours(2 * n);
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            neighbours[i] = col_indices[j];
        }
    }

    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int start = row_offsets[u];
        int end = row_offsets[u + 1];
        for (int v = start; v < end; v++) {
            if (neighbours[u] > u && neighbours[v] > v) {
                int i = row_offsets[u];
                int j = row_offsets[v];
                while (i < end && j < end) {
                    if (neighbours[i] == neighbours[j]) {
                        count++;
                        i++;
                        j++;
                    } else if (neighbours[i] < neighbours[j]) {
                        i++;
                    } else {
                        j++;
                    }
                }
            }
        }
    }

    return count;
}