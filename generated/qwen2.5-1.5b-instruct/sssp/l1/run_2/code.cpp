#include <omp.h>
#include <vector>

using namespace std;

// Function to initialize distances with infinity except for the source node which is 0
void initDistances(vector<double>& dist) {
    for (int i = 0; i < dist.size(); ++i) {
        if (i != source) {
            dist[i] = numeric_limits<double>::infinity();
        } else {
            dist[i] = 0;
        }
    }
}

// Parallelized version of Bellman-Ford algorithm
void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    vector<double> dist(n);
    initDistances(dist);

    #pragma omp parallel for reduction(+:dist)
    for (int k = 0; k < n - 1; ++k) {
        for (int i = 0; i < m; ++i) {
            if (weight[i] > 0 && dist[dst[i]] > dist[src[i]] + weight[i]) {
                dist[dst[i]] = dist[src[i]] + weight[i];
            }
        }
    }

    // Check for negative cycles
    bool hasNegativeCycle = false;
    for (int i = 0; i < m; ++i) {
        if (weight[i] > 0 && dist[dst[i]] > dist[src[i]] + weight[i]) {
            hasNegativeCycle = true;
            break;
        }
    }

    if (!hasNegativeCycle) {
        for (int i = 0; i < n; ++i) {
            if (dist[i] == numeric_limits<double>::infinity()) {
                cout << "Vertex " << i << " is unreachable." << endl;
            } else {
                cout << "Shortest path from " << source << " to " << i << ": " << dist[i] << endl;
            }
        }
    } else {
        cout << "Graph contains a negative cycle." << endl;
    }
}