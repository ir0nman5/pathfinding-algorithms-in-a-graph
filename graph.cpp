#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <random>
#include <chrono>
#include <iomanip>
#include <functional>

using namespace std;

const int INF = numeric_limits<int>::max();
using Graph = vector<vector<pair<int, int>>>;

void dijkstra(int n, int start, const Graph& adj) {
    vector<int> dist(n, INF);
    dist[start] = 0;

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    pq.push({ 0, start });

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({ dist[v], v });
            }
        }
    }
}

bool bellman_ford(int n, int start, const Graph& adj, vector<int>& dist) {
    dist.assign(n, INF);
    dist[start] = 0;

    for (int i = 0; i < n - 1; ++i) {
        bool changed = false;
        for (int u = 0; u < n; ++u) {
            if (dist[u] == INF) continue;
            for (const auto& [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    changed = true;
                }
            }
        }
        if (!changed) break;
    }

    for (int u = 0; u < n; ++u) {
        if (dist[u] == INF) continue;
        for (const auto& [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                return false;
            }
        }
    }
    return true;
}

Graph generatePositiveGraph(int V, int edges_per_node) {
    Graph adj(V);
    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<> dist_vertex(0, V - 1);
    uniform_int_distribution<> dist_weight(1, 100);

    for (int u = 0; u < V; ++u) {
        for (int k = 0; k < edges_per_node; ++k) {
            int v = dist_vertex(gen);
            int w = dist_weight(gen);
            adj[u].push_back({ v, w });
        }
    }
    return adj;
}

Graph generateNegativeGraph(int V, int edges_per_node) {
    Graph adj(V);
    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<> dist_vertex(0, V - 1);
    uniform_int_distribution<> dist_weight(-10, 20);

    for (int u = 0; u < V; ++u) {
        for (int k = 0; k < edges_per_node; ++k) {
            int v = dist_vertex(gen);
            int w = dist_weight(gen);
            adj[u].push_back({ v, w });
        }
    }
    return adj;
}

int main() {
    cout << fixed << setprecision(5);

    vector<int> sizes = { 50, 100, 300, 500, 1000, 2000 };
    int iterations = 50;

    struct DensityConfig {
        string name;
        function<int(int)> edges_per_node;
    };

    vector<DensityConfig> densities = {
        {"Sparse (10 edges/node)", [](int n) { return min(10, n - 1); }},
        {"Dense (N/2 edges/node)", [](int n) { return max(1, n / 2); }}
    };

    for (const auto& dens : densities) {
        cout << "\n==============================================\n";
        cout << "Density type: " << dens.name << "\n";
        cout << "Vertices,Edges,Avg_Dijkstra(ms),Avg_BellmanFord(ms)\n";

        for (int n : sizes) {
            int edges_per_node = dens.edges_per_node(n);
            double time_d = 0.0;
            double time_bf = 0.0;

            for (int i = 0; i < iterations; ++i) {
                Graph g = generatePositiveGraph(n, edges_per_node);

                auto t1 = chrono::high_resolution_clock::now();
                dijkstra(n, 0, g);
                auto t2 = chrono::high_resolution_clock::now();

                vector<int> dist;
                auto t3 = chrono::high_resolution_clock::now();
                bellman_ford(n, 0, g, dist);
                auto t4 = chrono::high_resolution_clock::now();

                time_d += chrono::duration<double, milli>(t2 - t1).count();
                time_bf += chrono::duration<double, milli>(t4 - t3).count();
            }

            cout << n << ","
                << (long long)n * edges_per_node << ","
                << time_d / iterations << ","
                << time_bf / iterations << "\n";
        }
    }

    cout << "\n==== Demonstration of Bellman Ford with negative weights ====\n";

    Graph demo(3);
    demo[0].push_back({ 1, 4 });
    demo[0].push_back({ 2, 5 });
    demo[1].push_back({ 2, -10 });

    vector<int> dist;
    bool ok = bellman_ford(3, 0, demo, dist);

    if (ok) {
        for (int i = 0; i < 3; ++i)
            cout << "Distance from 0 to " << i << " = " << dist[i] << "\n";
    }
    else {
        cout << "Negative cycle detected\n";
    }

    cout << "\n==== Random graph with negative weights ====\n";
    Graph negGraph = generateNegativeGraph(10, 4);

    if (bellman_ford(10, 0, negGraph, dist))
        cout << "No negative cycle detected\n";
    else
        cout << "Negative cycle detected\n";

    cout << "\nProgram finished successfully.\n";
    return 0;
}
