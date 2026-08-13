#include <omp.h>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(1, source);
    std::vector<int> next_frontier;
    std::vector<bool> discovered(n, false);
    dist[source] = 0;
    discovered[source] = true;
    int level = 0;

    omp_set_num_threads(4); // Set the number of threads

    #pragma omp parallel
    {
        #pragma omp for schedule(static)
        for (int i = 0; i < frontier.size(); ++i) {
            int u = frontier[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (!discovered[v]) {
                    #pragma omp atomic
                    dist[v] = level + 1;
                    discovered[v] = true;
                    next_frontier.push_back(v);
                }
            }
        }

        #pragma omp barrier

        #pragma omp single
        {
            std::swap(frontier, next_frontier);
            ++level;
        }
    }
}