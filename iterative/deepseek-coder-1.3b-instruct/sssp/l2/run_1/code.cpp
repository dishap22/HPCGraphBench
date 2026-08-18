#include <vector>
#include <algorithm>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    std::vector<double> dist_vec(n, std::numeric_limits<double>::infinity());
    dist_vec[source] = 0.0;

    for (int iter = 0; iter < n - 1; ++iter) {
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; ++i) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            double new_dist = dist_vec[u] + w;
            if (new_dist < dist_vec[v]) {
                #pragma omp atomic
                dist_vec[v] = new_dist;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        dist[i] = dist_vec[i];
    }
}