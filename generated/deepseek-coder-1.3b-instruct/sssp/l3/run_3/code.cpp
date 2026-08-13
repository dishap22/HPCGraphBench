#include <algorithm>
#include <limits>
#include <omp.h>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    std::fill(dist, dist + n, std::numeric_limits<double>::infinity());
    dist[source] = 0;

    bool changed;
    int pass = 0;

    while (pass < n - 1) {
        changed = false;

        #pragma omp parallel for schedule(static)
        for (int i = 0; i < m; i++) {
            int u = src[i];
            int v = dst[i];
            double w = weight[i];

            if (dist[u] + w < dist[v]) {
                double newDist = dist[u] + w;
                if (newDist < dist[v]) {
                    dist[v] = newDist;
                    changed = true;
                }
            }
        }

        if (!changed) {
            break;
        }

        pass++;
    }
}