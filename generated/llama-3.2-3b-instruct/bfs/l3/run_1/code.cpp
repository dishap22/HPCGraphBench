#include <iostream>
#include <vector>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances to -1 for all vertices
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Initialize the frontier with the source vertex
    std::vector<int> frontier = {source};

    int level = 0;

    #pragma omp parallel for
    {
        #pragma omp for schedule(static)
        {
            #pragma omp task
            {
                std::vector<int> local_next_frontier;
                for (int u : frontier) {
                    for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                        int v = col_indices[i];
                        if (dist[v] == -1) {
                            #pragma omp critical
                            {
                                dist[v] = level + 1;
                                local_next_frontier.push_back(v);
                            }
                        }
                    }
                }
                #pragma omp critical
                {
                    frontier = local_next_frontier;
                }
            }
        }
        level++;
    }

    #pragma omp critical
    {
        frontier = std::move(frontier);
    }
}