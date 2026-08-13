#include <omp.h>
#include <algorithm>

// Function to find the index of the first element greater than x in a sorted array.
int find_greater_index(const std::vector<int>& arr, int x) {
    auto it = std::lower_bound(arr.begin(), arr.end(), x);
    return it != arr.end() ? static_cast<int>(it - arr.begin()) : -1;
}

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize the result counter
    long long count = 0;

    // Parallel region to process all vertices
    #pragma omp parallel for schedule(static)
    for (int u = 0; u < n; ++u) {
        int local_count = 0;

        // Inner loop to iterate through potential neighbors of u
        for (int v = u + 1; v < n; ++v) {
            // Find the indices of the first neighbors of u and v that are greater than v
            int i = find_greater_index(col_indices, u);
            int j = find_greater_index(col_indices, v);

            // Merge-style intersection to count common neighbors
            while (i >= 0 && j >= 0) {
                int a = col_indices[i];
                int b = col_indices[j];

                if (a == b) {
                    local_count++;
                    --i;
                    --j;
                } else if (a < b) {
                    --i;
                } else {
                    --j;
                }
            }
        }

        // Atomically add the local count to the global count
        #pragma omp atomic
        count += local_count;
    }

    return count;
}