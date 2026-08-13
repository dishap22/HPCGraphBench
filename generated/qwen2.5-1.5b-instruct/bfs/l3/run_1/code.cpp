#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> next_frontiers(num_threads);

    // Initialize distances and start with the source node
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Main loop
    for (int level = 0; !frontier.empty(); ++level) {
        int current_level_size = frontier.size();

        // Parallel loop over threads
#pragma omp parallel for schedule(static)
        for (int i = 0; i < current_level_size; ++i) {
            int u = frontier[i];
            int next_level_size = next_frontiers[u].size();

            // Process neighbors
            for (int j = 0; j < next_level_size; ++j) {
                int v = next_frontiers[u][j];

                // Update distance if it's not already known
                if (dist[v] == -1) {
                    dist[v] = level + 1;
                    frontier.push_back(v); // Add to next frontier
                }
            }

            // Merge discoveries from this thread into the global frontier
            for (int j = 0; j < next_level_size; ++j) {
                next_frontiers[u][j] = frontier.back();
                frontier.pop_back();
            }
        }

        // Move to the next level
        frontier.resize(0);
        for (auto& f : next_frontiers) {
            frontier.insert(frontier.end(), f.begin(), f.end());
        }
        next_frontiers.clear();
    }
}