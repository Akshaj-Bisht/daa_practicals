#include <iostream>
#include <vector>
#include <limits>
using namespace std;

const long long NO_EDGE = numeric_limits<long long>::max();

void prim(const vector<vector<long long>>& graph) {
    int vertices = static_cast<int>(graph.size());
    vector<long long> cost(vertices, NO_EDGE);
    vector<int> parent(vertices, -1);
    vector<int> inTree(vertices, 0);
    cost[0] = 0;

    for (int i = 0; i < vertices; i++) {
        // Choose the cheapest edge into a vertex outside the tree.
        int best = -1;
        for (int v = 0; v < vertices; v++) {
            if (!inTree[v] && cost[v] != NO_EDGE && (best == -1 || cost[v] < cost[best])) {
                best = v;
            }
        }
        if (best == -1) {
            cout << "The graph is disconnected. No minimum spanning tree exists.\n";
            return;
        }
        inTree[best] = 1;

        for (int v = 0; v < vertices; v++) {
            long long weight = graph[best][v];
            if (!inTree[v] && weight < cost[v]) {
                cost[v] = weight;
                parent[v] = best;
            }
        }
    }

    long long total = 0;
    cout << "Minimum spanning tree edges (u v weight):\n";
    for (int v = 1; v < vertices; v++) {
        cout << parent[v] << ' ' << v << ' ' << cost[v] << '\n';
        total += cost[v];
    }
    cout << "Total weight: " << total << '\n';
}

int main() {
    int vertices, edges;
    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> vertices >> edges) || vertices <= 0 || edges < 0) {
        cerr << "Enter a positive vertex count and a nonnegative edge count.\n";
        return 1;
    }

    // NO_EDGE lies outside the range of the input edge weights.
    vector<vector<long long>> graph(vertices, vector<long long>(vertices, NO_EDGE));
    cout << "Enter undirected edges as u v weight (vertices start at 0):\n";
    for (int i = 0; i < edges; i++) {
        int u, v, weight;
        if (!(cin >> u >> v >> weight) || u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cerr << "Invalid edge.\n";
            return 1;
        }
        if (weight < graph[u][v]) {
            graph[u][v] = weight;
            graph[v][u] = weight;
        }
    }
    prim(graph);
}
