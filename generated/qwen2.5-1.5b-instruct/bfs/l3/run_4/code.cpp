#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();
    std::vector<int> frontier(num_threads);
    std::vector<std::vector<int>> next_frontier(num_threads);

    // Initialize distances and start BFS from the source
    for (int i = 0; i <= n; ++i) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Parallel loop with OpenMP
#pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < n; ++i) {
        int u = i;
        std::vector<int> local_next_frontier;

        // Find neighbors of u
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                local_next_frontier.push_back(v);
            }
        }

        // Merge local discoveries into global frontier
        for (int v : local_next_frontier) {
            next_frontier[omp_get_thread_num()].push_back(v);
        }
    }

    // Main loop to process levels
    int level = 0;
    while (!next_frontier.empty()) {
        std::vector<int> current_frontier(next_frontier.size());
        for (int i = 0; i < num_threads; ++i) {
            current_frontier[i] = next_frontier[i].front();
            next_frontier[i].pop_front();
        }

        // Process current frontier
        for (int u : current_frontier) {
            for (int v : col_indices[row_offsets[u]:row_offsets[u + 1]]) {
                if (dist[v] == -1) {
                    dist[v] = level + 1;
                    next_frontier[omp_get_thread_num()].push_back(v);
                }
            }
        }

        // Move to the next level
        level++;
    }
}