#include <omp.h>
#include <vector>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    const int num_threads = omp_get_max_threads();

    // Initialize distance array with -1 and set distance of source node to 0.
    std::fill(dist, dist + n + 1, -1);
    dist[source] = 0;

    // Create an empty global shared collection for the frontier.
    std::vector<int> frontier(n + 2, 0);

    // Parallel loop over threads.
    for (int i = 0; i < num_threads; ++i) {
        int start = i * (n + 2) / num_threads;
        int end = (i + 1) * (n + 2) / num_threads;

        // Local frontier for each thread.
        std::vector<int> local_frontier(end - start);

        // Parallel loop over elements in the local frontier.
        #pragma omp parallel for private(local_frontier[i]) reduction(+:local_frontier)
        for (int j = start; j < end; ++j) {
            int u = row_offsets[j];

            // For each neighbor of u.
            for (int k = u; k < u + col_indices[j]; ++k) {
                int v = col_indices[j];

                // If the distance to v is still -1, mark it as visited.
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;

                    // Add v to the local frontier.
                    local_frontier.push_back(v);
                }
            }
        }

        // Append the local frontier to the global shared frontier.
        #pragma omp atomic capture
        for (auto& x : local_frontier) {
            frontier[x]++;
        }
    }

    // Merge the frontiers from all threads.
    for (int i = 0; i < n + 2; ++i) {
        frontier[i] += frontier[i + 1];
    }

    // Finalize the distance array.
    for (int i = 0; i <= n; ++i) {
        dist[i] = frontier[i];
    }
}