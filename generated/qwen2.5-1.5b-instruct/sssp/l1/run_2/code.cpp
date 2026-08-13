#include <omp.h>
#include <vector>

using namespace std;

// Function to initialize distances with infinity except for the source node
void initDistances(vector<double>& dist) {
    #pragma omp parallel for
    for (int i = 0; i < dist.size(); ++i) {
        if (i != source)
            dist[i] = numeric_limits<double>::infinity();
        else
            dist[i] = 0;
    }
}

// Parallelized version of Bellman-Ford algorithm
void bellmanFordParallel(int n, int m, const vector<int>& src, const vector<int>& dst, const vector<double>& weight, int source, vector<double>& dist) {
    // Initialize distances array
    initDistances(dist);

    // Relaxation loop
    for (int i = 1; i <= n - 1; ++i) {
        #pragma omp parallel for reduction(+:dist)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }

        // Check for negative-weight cycles
        bool hasNegativeCycle = false;
        #pragma omp parallel for reduction(+:hasNegativeCycle)
        for (int j = 0; j < m; ++j) {
            int u = src[j];
            int v = dst[j];
            double w = weight[j];

            if (dist[u] + w < dist[v]) {
                hasNegativeCycle = true;
                break;
            }
        }

        if (hasNegativeCycle) {
            cout << "Graph contains a negative-weight cycle." << endl;
            return;
        }
    }

    // Final relaxation step
    #pragma omp parallel for reduction(+:dist)
    for (int j = 0; j < m; ++j) {
        int u = src[j];
        int v = dst[j];
        double w = weight[j];

        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
        }
    }
}