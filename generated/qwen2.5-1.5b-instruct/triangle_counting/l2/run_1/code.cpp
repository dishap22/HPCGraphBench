#include <omp.h>
#include <algorithm>

// Function to find the intersection of two sorted ranges
std::vector<int> intersect_sorted(const std::vector<int>& vec1, const std::vector<int>& vec2) {
    size_t i = 0;
    size_t j = 0;
    std::vector<int> result;

    while (i < vec1.size() && j < vec2.size()) {
        if (vec1[i] == vec2[j]) {
            result.push_back(vec1[i]);
            ++i;
            ++j;
        } else if (vec1[i] < vec2[j]) {
            ++i;
        } else {
            ++j;
        }
    }

    return result;
}

// Parallelized function to count triangles in an undirected graph
long long count_triangles(int n, int* row_offsets, int* col_indices) {
    // Initialize variables
    long long total_triangles = 0;
    int num_threads = omp_get_max_threads();

    #pragma omp parallel for reduction(+:total_triangles)
    for (int u = 0; u < n; ++u) {
        auto& neighbors_u = col_indices + row_offsets[u];
        auto end_u = row_offsets[u + 1];

        for (; u < end_u; ++u) {
            int v = neighbors_u[u];
            if (v > u) {
                auto& neighbors_v = col_indices + row_offsets[v];
                auto end_v = row_offsets[v + 1];

                for (; v < end_v; ++v) {
                    int w = neighbors_v[v];
                    if (w > v) {
                        auto common_neighbors = intersect_sorted(neighbors_u.begin(), neighbors_v.begin());
                        total_triangles += static_cast<long long>(common_neighbors.size());

                        // Ensure no overlap between threads
                        for (auto it = common_neighbors.begin(); it != common_neighbors.end();) {
                            if (it != common_neighbors.begin()) {
                                --it;
                                if (*it == *prev(it)) {
                                    it = common_neighbors.erase(prev(it));
                                } else {
                                    ++it;
                                }
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    return total_triangles;
}