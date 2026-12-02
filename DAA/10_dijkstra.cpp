#include <iostream>
#include <vector>
using namespace std;

void dijkstra(const vector<vector<int>>& graph, int source) {
    int vertices = static_cast<int>(graph.size());
    vector<long long> distance(vertices, -1);
    vector<int> settled(vertices, 0);
    distance[source] = 0;

    for (int i = 0; i < vertices; i++) {
        // Find the closest reachable vertex whose distance is not final.
        int closest = -1;
        for (int v = 0; v < vertices; v++) {
            if (!settled[v] && distance[v] != -1 &&
                (closest == -1 || distance[v] < distance[closest])) {
                closest = v;
            }
        }
        if (closest == -1) {
            break;
        }
        settled[closest] = 1;

        for (int v = 0; v < vertices; v++) {
            int weight = graph[closest][v];
            if (weight >= 0 && !settled[v]) {
                long long candidate = distance[closest] + weight;
                if (distance[v] == -1 || candidate < distance[v]) {
                    distance[v] = candidate;
                }
            }
        }
    }

    cout << "Vertex  Distance from " << source << '\n';
    for (int v = 0; v < vertices; v++) {
        cout << v << "       ";
        if (distance[v] == -1) {
            cout << "Unreachable\n";
        } else {
            cout << distance[v] << '\n';
        }
    }
}

int main() {
    int vertices, edges;
    cout << "Enter the number of vertices and edges: ";
    if (!(cin >> vertices >> edges) || vertices <= 0 || edges < 0) {
        cerr << "Enter a positive vertex count and a nonnegative edge count.\n";
        return 1;
    }

    vector<vector<int>> graph(vertices, vector<int>(vertices, -1));
    cout << "Enter directed edges as u v weight (vertices start at 0):\n";
    for (int i = 0; i < edges; i++) {
        int u, v, weight;
        if (!(cin >> u >> v >> weight) || u < 0 || u >= vertices ||
            v < 0 || v >= vertices || weight < 0) {
            cerr << "Enter valid endpoints and a nonnegative edge weight.\n";
            return 1;
        }
        if (graph[u][v] == -1 || weight < graph[u][v]) {
            graph[u][v] = weight;
        }
    }

    int source;
    cout << "Enter the source vertex: ";
    if (!(cin >> source) || source < 0 || source >= vertices) {
        cerr << "Invalid source vertex.\n";
        return 1;
    }
    cout << '\n';
    dijkstra(graph, source);
}
