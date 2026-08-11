#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int* neighbors = col_indices + row_offsets[u];
        int size = row_offsets[u + 1] - row_offsets[u];
        for (int v = u + 1; v < n; v++) {
            int* neighbors_v = col_indices + row_offsets[v];
            int size_v = row_offsets[v + 1] - row_offsets[v];
            int i = 0, j = 0;
            while (i < size && j < size_v) {
                int a = neighbors[i];
                int b = neighbors_v[j];
                if (a == b) {
                    count++;
                    i++;
                    j++;
                } else if (a < b) {
                    i++;
                } else {
                    j++;
                }
            }
        }
    }
    return count;
}
<jupyter_output>
<empty_output>