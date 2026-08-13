#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long total_triangles = 0;

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; u++) {
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            for (int w = row_offsets[col_indices[v]]; w < row_offsets[col_indices[v] + 1]; w++) {
                if (col_indices[v] != col_indices[w]) {
                    total_triangles++;
                }
            }
        }
    }

    return total_triangles;
}