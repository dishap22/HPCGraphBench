#include <omp.h>
#include <vector>
#include <atomic>
#include <cstring>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    if (n <= 0) return;

    for (int i = 0; i < n; i++) dist[i] = -1;
    if (source < 0 || source >= n) return;
    dist[source] = 0;

    // Use atomic-friendly distance array for safe concurrent claims
    std::vector<std::atomic<int>> visited(n);
    for (int i = 0; i < n; i++) visited[i].store(-1, std::memory_order_relaxed);
    visited[source].store(0, std::memory_order_relaxed);

    std::vector<int> current_frontier;
    std::vector<int> next_frontier;
    current_frontier.push_back(source);

    int level = 0;

    while (!current_frontier.empty()) {
        int frontier_size = (int)current_frontier.size();

        // Thread-local buffers to avoid contention on a shared vector
        int num_threads = 1;
        #pragma omp parallel
        {
            #pragma omp single
            num_threads = omp_get_num_threads();
        }

        std::vector<std::vector<int>> local_next(num_threads);

        #pragma omp parallel
        {
            int tid = omp_get_thread_num();
            std::vector<int>& local_buf = local_next[tid];

            #pragma omp for schedule(dynamic, 64)
            for (int idx = 0; idx < frontier_size; idx++) {
                int u = current_frontier[idx];
                int start = row_offsets[u];
                int end = row_offsets[u + 1];

                for (int e = start; e < end; e++) {
                    int v = col_indices[e];

                    int expected = -1;
                    // Atomically claim this vertex if unvisited
                    if (visited[v].compare_exchange_strong(
                            expected, level + 1,
                            std::memory_order_relaxed,
                            std::memory_order_relaxed)) {
                        local_buf.push_back(v);
                    }
                }
            }
        }

        // Merge thread-local buffers into next_frontier
        next_frontier.clear();
        size_t total = 0;
        for (int t = 0; t < num_threads; t++) total += local_next[t].size();
        next_frontier.reserve(total);
        for (int t = 0; t < num_threads; t++) {
            next_frontier.insert(next_frontier.end(),
                                  local_next[t].begin(), local_next[t].end());
        }

        current_frontier.swap(next_frontier);
        level++;
    }

    // Copy results back to plain int array
    for (int i = 0; i < n; i++) {
        dist[i] = visited[i].load(std::memory_order_relaxed);
    }
}
