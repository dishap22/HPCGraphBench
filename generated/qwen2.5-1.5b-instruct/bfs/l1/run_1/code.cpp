#include <omp.h>
#include <vector>

void bfs(int n, std::vector<int>& row_offsets, std::vector<int>& col_indices, int source, std::vector<int>& dist) {
    const int MAX_DISTANCE = 20; // Set an appropriate maximum distance value

    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }

    dist[source] = 0;

#pragma omp parallel for default(none) shared(row_offsets, col_indices, dist, source)
    for (int i = 0; i < n + 1; ++i) {
        if (row_offsets[i + 1] != row_offsets[i]) { // Check if there is any edge between current node and next node
            int start_index = row_offsets[i];
            int end_index = row_offsets[i + 1];

            while (start_index < end_index) {
                int j = col_indices[start_index++];
                dist[j] = dist[source] + 1;
            }
        }
    }
}