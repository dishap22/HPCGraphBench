#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int* neighbours = col_indices + row_offsets[u];
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            int* neighbours_v = col_indices + row_offsets[v];
            int i = lower_bound(neighbours, neighbours + row_offsets[u], neighbours_v[0]) - neighbours;
            int j = lower_bound(neighbours_v, neighbours_v + row_offsets[v], neighbours[0]) - neighbours_v;
            while (i < row_offsets[u] && j < row_offsets[v]) {
                if (neighbours[i] == neighbours_v[j]) {
                    #pragma omp atomic
                    count++;
                    i++;
                    j++;
                } else if (neighbours[i] < neighbours_v[j]) {
                    i++;
                } else {
                    j++;
                }
            }
        }
    }
    return count;
}