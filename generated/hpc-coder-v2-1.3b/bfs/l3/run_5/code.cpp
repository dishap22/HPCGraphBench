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
                for (int u : frontier) {
                    for (int v : row_offsets[u]) {
                        if (dist[v] == -1) {
                            #pragma omp atomic
                            dist[v] = level + 1;
                            local_next_frontier.push_back(v);
                        }
                    }
                }

                #pragma omp critical
                {
                    frontier.swap(local_next_frontier);
                    level++;
                }
            }
        }
    }
}