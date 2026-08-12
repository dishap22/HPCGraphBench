#include <omp.h>
#include <vector>
#include <queue>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier;
    frontier.push_back(source);
    dist[source] = 0;
    int level = 0;

    while (!frontier.empty()) {
        std::vector<int> next_frontier;
        omp_lock_t lock;
        omp_init_lock(&lock);

        #pragma omp parallel for private(next_frontier) shared(lock)
        for (int u : frontier) {
            for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                int v = col_indices[i];
                if (dist[v] == -1) {
                    omp_set_lock(&lock);
                    if (dist[v] == -1) {
                        dist[v] = level + 1;
                        next_frontier.push_back(v);
                    }
                    omp_unset_lock(&lock);
                }
            }
        }

        omp_destroy_lock(&lock);
        frontier = next_frontier;
        level++;
    }
}