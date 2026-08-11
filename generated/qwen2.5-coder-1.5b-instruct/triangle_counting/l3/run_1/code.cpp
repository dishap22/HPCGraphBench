#include <omp.h>
#include <vector>

long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;

    // Iterate over all vertices
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; ++u) {
        // Get the start and end indices of the current vertex's neighbors
        int start_u = row_offsets[u];
        int end_u = row_offsets[u + 1];

        // Sort the neighbors of the current vertex
        std::sort(col_indices + start_u, col_indices + end_u);

        // Iterate over all neighbors of the current vertex
        for (int i = start_u; i < end_u; ++i) {
            int v = col_indices[i];

            // If v is greater than u, we need to find common neighbors with v
            if (v > u) {
                // Get the start and end indices of the neighbors of v
                int start_v = row_offsets[v];
                int end_v = row_offsets[v + 1];

                // Sort the neighbors of v
                std::sort(col_indices + start_v, col_indices + end_v);

                // Initialize pointers for merging the two sorted lists
                int i = start_u;
                int j = start_v;

                // Merge the two sorted lists and count common neighbors
                while (i < end_u && j < end_v) {
                    int a = col_indices[i];
                    int b = col_indices[j];

                    if (a == b) {
                        count += 1;
                        i++;
                        j++;
                    } else if (a < b) {
                        i++;
                    } else {
                        j++;
                    }
                }
            }
        }
    }

    return count;
}