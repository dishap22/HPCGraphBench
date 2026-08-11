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
            int vertex1 = col_indices[j];
            for (int k = j + 1; k < end; k++) {
                int vertex2 = col_indices[k];
                for (int l = k + 1; l < end; l++) {
                    int vertex3 = col_indices[l];
                    if (vertex1 < vertex2 && vertex2 < vertex3) {
                        count++;
                    }
                }
            }
        }
    }

    return count;
}