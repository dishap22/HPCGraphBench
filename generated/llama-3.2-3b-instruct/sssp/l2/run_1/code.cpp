#include <iostream>
#include <vector>
#include <algorithm>
#include <atomic>
#include <thread>
#include <numeric>

void sssp(int n, int m, int* src, int* dst, double* weight, int source, double* dist) {
    // Initialize distances to infinity
    std::fill(dist, dist + n, INFINITY);
    dist[source] = 0.0;

    // Create a vector of edges
    std::vector<std::tuple<int, int, double>> edges;
    for (int i = 0; i < m; i++) {
        edges.emplace_back(src[i], dst[i], weight[i]);
    }

    // Define a function to relax an edge
    auto relaxEdge = [&](int u, int v, double w) {
        if (dist[u] + w < dist[v]) {
            std::atomic_update(dist[v], dist[u] + w);
        }
    };

    // Create a vector of threads
    std::vector<std::thread> threads;
    for (const auto& edge : edges) {
        threads.emplace_back(relaxEdge, std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
    }

    // Wait for all threads to finish
    std::vector<std::atomic<bool>> done(n, false);
    for (auto& t : threads) {
        t.join();
        for (int i = 0; i < n; i++) {
            if (dist[i] != INFINITY) {
                done[i] = true;
            }
        }
    }

    // Check for convergence
    bool converged = true;
    for (const auto& d : dist) {
        if (d != INFINITY) {
            converged = false;
            break;
        }
    }

    // Repeat until convergence or n-1 passes
    int passes = 0;
    while (!converged && passes < n - 1) {
        // Reset done vector
        std::fill(done.begin(), done.end(), false);

        // Relax edges in parallel
        std::vector<std::thread> newThreads;
        for (const auto& edge : edges) {
            newThreads.emplace_back(relaxEdge, std::get<0>(edge), std::get<1>(edge), std::get<2>(edge));
        }

        // Wait for all threads to finish
        for (auto& t : newThreads) {
            t.join();
            for (int i = 0; i < n; i++) {
                if (dist[i] != INFINITY) {
                    done[i] = true;
                }
            }
        }

        // Check for convergence
        converged = true;
        for (const auto& d : dist) {
            if (d != INFINITY) {
                converged = false;
                break;
            }
        }

        passes++;
    }
}