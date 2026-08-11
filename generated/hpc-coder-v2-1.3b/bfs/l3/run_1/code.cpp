void bfs(int n, int* row_offsets, int* col_indices, int source, int* dist) {
    // Initialize the distance array
    for (int i = 0; i < n; i++) {
        dist[i] = -1;
    }

    // Enqueue the source vertex
    std::queue<int> queue;
    queue.push(source);

    // While the queue is not empty
    while (!queue.empty()) {
        // Dequeue a vertex
        int u = queue.front();
        queue.pop();

        // For each neighbor of u
        for (int v = row_offsets[u]; v < row_offsets[u + 1]; v++) {
            // If the distance to v is -1
            if (dist[col_indices[v]] == -1) {
                // Update the distance to v
                dist[col_indices[v]] = dist[u] + 1;
                // Enqueue v
                queue.push(col_indices[v]);
            }
        }
    }
}