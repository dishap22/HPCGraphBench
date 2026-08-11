#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;
    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; u++) {
        int row_start = row_offsets[u];
        int row_end = row_offsets[u + 1];
        for (int v = row_start; v < row_end; v++) {
            int start = col_indices[v];
            int end = col_indices[v + 1];
            for (int w = start; w < end; w++) {
                if (col_indices[w] > u) {
                    total_triangles++;
                }
            }
        }
    }
    return total_triangles;
}