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

    #pragma omp parallel
    {
        #pragma omp single
        {
            while (!frontier.empty()) {
                next_frontier.clear();
                #pragma omp parallel for private(next_frontier)
                for (int u : frontier) {
                    for (int i = row_offsets[u]; i < row_offsets[u + 1]; ++i) {
                        int v = col_indices[i];
                        if (!discovered[v]) {
                            #pragma omp atomic
                            dist[v] = level + 1;
                            discovered[v] = true;
                            next_frontier.push_back(v);
                        }
                    }
                }
                frontier = next_frontier;
                ++level;
            }
        }
    }
}