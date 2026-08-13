#include <omp.h>
#include <iostream>

// Function to find the index of the first element greater than x in a sorted array
int find_greater_index(const int* arr, const int size, int x) {
    int low = 0;
    int high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] >= x) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return low;
}

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the result counter
    long long count = 0;

    // Parallel region with OpenMP
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int local_count = 0;
        for (int v = u + 1; v < n; ++v) {
            // Find the indices of the first neighbor of u and v that are greater than v
            int i = find_greater_index(col_indices, row_offsets[u], v);
            int j = find_greater_index(col_indices, row_offsets[v], v);

            // Merge-style intersection to count common neighbors
            while (i < row_offsets[u] && j < row_offsets[v]) {
                int a = col_indices[i];
                int b = col_indices[j];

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

        // Add the local count to the global count
        count += local_count;
    }

    return count;
}