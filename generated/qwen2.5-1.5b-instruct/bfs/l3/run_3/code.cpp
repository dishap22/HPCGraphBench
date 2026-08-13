#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> local_next_frontiers(num_threads);
    std::vector<bool> updates(num_threads, false);

    // Initialize distances and start BFS from the source
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Main loop
    int level = 0;
    while (!std::all_of(frontier.begin(), frontier.end(), [](bool b){ return !b; })) {
        int next_level_size = 0;
        for (int tid = 0; tid < num_threads; ++tid) {
            if (frontier[tid]) {
                ++next_level_size;
            }
        }

        // Parallel for loop over threads
        #pragma omp parallel for schedule(static)
        for (int tid = 0; tid < num_threads; ++tid) {
            bool has_updates = false;
            int current_level_size = 0;
            for (int j = 0; j < row_offsets[tid + 1]; ++j) {
                int u = col_indices[j];
                if (dist[u] == -1 && !updates[tid]) {
                    dist[u] = level + 1;
                    has_updates = true;
                    current_level_size++;
                }
            }
            if (has_updates) {
                local_next_frontiers[tid].resize(current_level_size);
                for (int k = 0; k < current_level_size; ++k) {
                    local_next_frontiers[tid][k] = frontier[k];
                }
            } else {
                local_next_frontiers[tid].clear();
            }
        }

        // Merge local discoveries into global frontier
        for (int tid = 0; tid < num_threads; ++tid) {
            if (!local_next_frontiers[tid].empty()) {
                frontier.insert(frontier.end(), local_next_frontiers[tid].begin(), local_next_frontiers[tid].end());
            }
        }

        // Move to the next level
        frontier.erase(std::remove_if(frontier.begin(), frontier.end(), [](bool b){ return !b; }), frontier.end());
        level += 1;
    }
}