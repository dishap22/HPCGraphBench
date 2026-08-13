#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    #pragma omp parallel
    {
        #pragma omp single
        {
            vector<int> frontier = {source};
            vector<int> local_next_frontier;
            dist[source] = 0;
            int level = 0;

            while (!frontier.empty()) {
                #pragma omp for
                for (int i = 0; i < frontier.size(); i++) {
                    int u = frontier[i];
                    for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
                        if (dist[col_indices[v]] == -1) {
                            #pragma omp atomic
                            dist[col_indices[v]] = level + 1;
                            local_next_frontier.push_back(col_indices[v]);
                        }
                    }
                }
                #pragma omp critical
                {
                    frontier.clear();
                    frontier.insert(frontier.end(), local_next_frontier.begin(), local_next_frontier.end());
                    local_next_frontier.clear();
                }
                level++;
            }
        }
    }
}