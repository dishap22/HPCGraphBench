#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int MAX_LEVEL = 10;
    std::vector<int> current_level(n + 1, -1); // Initialize with -1 indicating unreachable
    std::vector<std::vector<int>> next_level(MAX_LEVEL);

    omp_set_num_threads(4); // Set number of threads to 4

    #pragma omp parallel for schedule(dynamic)
    for (int level = 0; level < MAX_LEVEL && !std::all_of(current_level.begin(), current_level.end(), [](int x){ return x != -1; }); ++level) {
        for (int i = 0; i <= row_offsets[source]; ++i) {
            int value = col_indices[i];
            if (value >= 0 && current_level[value] == -1) { // If neighbor hasn't been visited yet
                current_level[value] = level; // Mark as visited
                next_level[level].push_back(value); // Add to next level
            }
        }

        #pragma omp critical
        {
            std::swap(current_level, next_level[level]); // Swap current and next level
        }
    }

    // Update distances
    for (int i = 0; i <= row_offsets[source]; ++i) {
        int value = col_indices[i];
        if (value >= 0 && current_level[value] != -1) {
            dist[value] = current_level[value];
        }
    }
}