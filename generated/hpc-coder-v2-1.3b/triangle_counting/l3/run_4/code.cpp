long long count_triangles(int n, int* row_offsets, int* col_indices) {
    long long count = 0;
    #pragma omp parallel for reduction(+:count)
    for (int u = 0; u < n; u++) {
        int local_count = 0;
        for (int i = row_offsets[u]; i < row_offsets[u + 1]; i++) {
            int v = col_indices[i];
            if (v > u) {
                for (int j = row_offsets[u]; j < row_offsets[u + 1]; j++) {
                    int w = col_indices[j];
                    if (w > v) {
                        if (std::binary_search(col_indices + row_offsets[u], col_indices + row_offsets[u + 1], w)) {
                            local_count++;
                        }
                    }
                }
            }
        }
        #pragma omp atomic
        count += local_count;
    }
    return count;
}