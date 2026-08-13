#include <iostream>
#include <vector>
#include <algorithm>
#include <omp.h>

using namespace std;

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int i = 0; i < n; i++) {
        int start = row_offsets[i];
        int end = row_offsets[i + 1];
        for (int j = start; j < end; j++) {
            int v = col_indices[j];
            for (int k = start; k < end; k++) {
                if (k != j) {
                    int u = col_indices[k];
                    int l = lower_bound(col_indices + start, col_indices + end, v) - col_indices;
                    int r = lower_bound(col_indices + start, col_indices + end, u) - col_indices;
                    if (l < r) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}