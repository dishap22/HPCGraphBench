#include <omp.h>
#include <iostream>

// Function to find the index of the first element greater than x in a sorted array
int find_greater_index(const int* arr, const int size, int x) {
    int lo = 0;
    int hi = size - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] >= x) {
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the count of triangles
    long long count = 0;

    // Parallel region to iterate through all vertices
    #pragma omp parallel for schedule(static)
    for (int u = 0; u < n; ++u) {
        int local_count = 0;

        // Iterate through all potential neighbors of u
        for (int v = u + 1; v < n; ++v) {
            // Find the indices of the first neighbors of u and v that are greater than v
            int i = find_greater_index(col_indices, row_offsets[u], v);
            int j = find_greater_index(col_indices, row_offsets[v], v);

            // Merge the two neighbor lists to find common neighbors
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

            // Add the local count to the global count
            count += local_count;
        }
    }

    // Return the total count of triangles
    return count;
}