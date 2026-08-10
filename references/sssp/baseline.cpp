#include <omp.h>
#include <cstdint>
#include <cstring>
#include <limits>

// Lock-free atomic min for a double, implemented via CAS on the
// underlying 64-bit representation. Returns true if the value was updated.
static inline bool atomicMinDouble(double* addr, double val) {
    uint64_t* uaddr = reinterpret_cast<uint64_t*>(addr);
    uint64_t old_bits = __atomic_load_n(uaddr, __ATOMIC_RELAXED);
    double old_val;
    uint64_t new_bits;

    std::memcpy(&old_val, &old_bits, sizeof(double));
    while (val < old_val) {
        std::memcpy(&new_bits, &val, sizeof(uint64_t));
        if (__atomic_compare_exchange_n(uaddr, &old_bits, new_bits, true,
                                         __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
            return true;
        }
        // old_bits was updated by CAS to the current value; retry if we can still improve it.
        std::memcpy(&old_val, &old_bits, sizeof(double));
    }
    return false;
}

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    const double INF = std::numeric_limits<double>::infinity();

    #pragma omp parallel for schedule(static)
    for (int v = 0; v < n; v++) {
        dist[v] = INF;
    }
    dist[source] = 0.0;

    // Bellman-Ford: at most n-1 rounds of relaxing all edges.
    // Edges are processed in parallel each round; updates use a lock-free
    // atomic-min so concurrent writes to the same dist[v] are safe.
    // Reads of dist[u] may observe either the previous round's value or an
    // already-updated value from this round - either is safe because dist
    // only ever decreases monotonically, so this can only accelerate
    // convergence, never invalidate the n-1 round correctness bound.
    for (int iter = 1; iter <= n - 1; iter++) {
        int changed = 0;

        #pragma omp parallel for schedule(dynamic, 1024) reduction(|:changed)
        for (int e = 0; e < m; e++) {
            int u = src[e];
            int v = dst[e];
            double w = weight[e];

            double du = dist[u];
            if (du == INF) continue;

            double cand = du + w;
            if (cand < dist[v]) {
                if (atomicMinDouble(&dist[v], cand)) {
                    changed = 1;
                }
            }
        }

        if (!changed) break;
    }
}
