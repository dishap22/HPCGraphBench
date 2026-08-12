#include <omp.h>
#include <vector>
#include <queue>
#include <algorithm>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> frontier;
    frontier.push_back(source);
    dist[source] = 0;
    int level = 0;

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < frontier.size(); ++i) {
        int u = frontier[i];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; ++j) {
            int v = col_indices[j];
            if (dist[v] == -1) {
                #pragma omp atomic
                dist[v] = level + 1;
                frontier.push_back(v);
            }
        }
    }
}