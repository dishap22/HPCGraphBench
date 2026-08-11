#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    vector<int> adj_list(n);
    for (int i = 0; i < n; i++) {
        for (int j = row_offsets[i]; j < row_offsets[i + 1]; j++) {
            adj_list[i] = col_indices[j];
        }
    }

    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; u++) {
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            int w = adj_list[u];
            int count = 0;
            for (int x = row_offsets[w]; x < row_offsets[w + 1]; x++) {
                if (col_indices[x] > u && col_indices[x] < w) {
                    count++;
                }
            }
            total_triangles += count;
        }
    }

    return total_triangles;
}