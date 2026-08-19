void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    int* frontier = new int[n];
    int* next_frontier = new int[n];
    int* visited = new int[n];
    int* queue = new int[n];
    int front = 0, rear = 0;
    int level = 0;

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        frontier[i] = -1;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        frontier[i] = -1;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        queue[i] = -1;
    }

    queue[rear++] = source;
    frontier[source] = 0;
    visited[source] = 1;

    #pragma omp barrier

    while (front < rear) {
        int u = queue[front++];
        for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
            int v = col_indices[j];
            if (!visited[v]) {
                queue[rear++] = v;
                frontier[v] = frontier[u] + 1;
                visited[v] = 1;
            }
        }
        #pragma omp barrier
        level++;
    }

    for (int i = 0; i < n; i++) {
        dist[i] = frontier[i];
    }

    delete[] frontier;
    delete[] next_frontier;
    delete[] visited;
    delete[] queue;
}