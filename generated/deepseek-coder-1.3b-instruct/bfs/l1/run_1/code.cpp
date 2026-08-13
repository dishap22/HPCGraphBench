#include <vector>
#include <queue>
#include <omp.h>

void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    std::vector<int> distVector(n, -1);
    distVector[source] = 0;

    std::queue<int> q;
    q.push(source);

    #pragma omp parallel for schedule(dynamic)
    for(int i = 0; i < n; i++) {
        int current = q.front();
        q.pop();

        for(int j = row_offsets[current]; j < row_offsets[current + 1]; j++) {
            int neighbor = col_indices[j];
            if(distVector[neighbor] == -1) {
                distVector[neighbor] = distVector[current] + 1;
                q.push(neighbor);
            }
        }
    }

    for(int i = 0; i < n; i++) {
        dist[i] = distVector[i];
    }
}