void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity for all vertices
    dist_copy = new double[n];
    std::uninitialized_fill_n(dist_copy, n, std::numeric_limits<double>::infinity());
    dist_copy[source] = 0.0;

    // Relax edges in parallel
    #pragma omp parallel for num_threads(n)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];
            if (dist_copy[u] + w < dist_copy[v]) {
                dist_copy[v] = dist_copy[u] + w;
            }
        }
    }

    // Check for negative-weight cycles
    bool changed = true;
    while (changed) {
        changed = false;
        #pragma omp parallel for num_threads(n)
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int u = src[j];
                int v = dst[j];
                double w = weight[j];
                if (dist_copy[u] + w < dist_copy[v]) {
                    dist_copy[v] = dist_copy[u] + w;
                    changed = true;
                }
            }
        }
    }

    // Copy final distances to original array
    std::copy(dist_copy, dist_copy + n, dist);
}