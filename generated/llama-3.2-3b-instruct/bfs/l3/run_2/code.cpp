#include <iostream>
#include <vector>
#include <mutex>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize distances
    for (int i = 0; i <= n; i++) {
        dist[i] = -1;
    }
    dist[source] = 0;

    // Initialize frontier and level
    std::vector<int> frontier;
    frontier.push_back(source);
    int level = 0;

    #pragma omp parallel for
    {
        #pragma omp for schedule(static)
        {
            #pragma omp for schedule(static)
            {
                std::vector<int> local_next_frontier;
                #pragma omp for schedule(static)
                {
                    for (int u : frontier) {
                        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
                            int v = col_indices[i];
                            if (dist[v] == -1) {
                                std::lock_guard<std::mutex> lock(mutex);
                                dist[v] = level + 1;
                                local_next_frontier.push_back(v);
                            }
                        }
                    }
                }
                #pragma omp critical
                {
                    frontier.insert(frontier.end(), local_next_frontier.begin(), local_next_frontier.end());
                }
                level++;
            }
        }
    }
}