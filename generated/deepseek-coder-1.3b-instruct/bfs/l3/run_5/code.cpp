#include <omp.h>
#include <vector>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier(1, source);
    std::vector<int> next_frontier;
    dist[source] = 0;
    int level = 0;

    omp_set_num_threads(n);

    #pragma omp parallel
    {
        #pragma omp for schedule(static) private(next_frontier)
        for (int i = 0; i < frontier.size(); ++i) {
            int u = frontier[i];
            for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
                int v = col_indices[j];
                if (dist[v] == -1) {
                    #pragma omp atomic
                        dist[v] = level + 1;
                    next_frontier.push_back(v);
                }
            }
        }

        #pragma omp barrier

        #pragma omp single
        {
            frontier.swap(next_frontier);
            level++;
        }
    }
}