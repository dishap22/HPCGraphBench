#include <omp.h>
#include <vector>

// Function to find the index of the first element greater than val in a sorted vector
int binarySearch(const std::vector<int>& vec, int val) {
    int left = 0;
    int right = vec.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (vec[mid] > val) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }
    return left;
}

// Parallel triangle counting function using OpenMP
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        int local_count = 0;
        // Find the index of the first neighbor of u that is greater than u
        int i = binarySearch(col_indices, u);
        // Iterate through the neighbors of u starting from the found index
        for (int j = i; j < row_offsets[u + 1]; ++j) {
            int v = col_indices[j];
            // If v is greater than u, increment the local count
            if (v > u) {
                local_count++;
            }
        }
        // Add the local count to the total count
        count += local_count;
    }
    return count;
}