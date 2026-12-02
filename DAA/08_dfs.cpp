#include <iostream>
#include <vector>
using namespace std;

void dfs(const vector<vector<int>>& graph, const vector<int>& data, int vertex, vector<int>& visited) {
    visited[vertex] = 1;
    cout << data[vertex] << ' ';

    // Follow each unvisited neighbor before returning to this vertex.
    for (int i = 0; i < static_cast<int>(graph[vertex].size()); i++) {
        int neighbor = graph[vertex][i];
        if (!visited[neighbor]) {
            dfs(graph, data, neighbor, visited);
        }
    }
}

int main() {
    // Built-in undirected graph. Each node is labeled vertex(data).
    //
    //          0(10)
    //         /     \   (edges from 0)
    //     1(20)     2(30)
    //       |
    //     3(40)
    //
    // The index is the vertex number. Each list contains its neighbors.
    vector<vector<int>> graph = {{1, 2}, {0, 3}, {0}, {1}};
    vector<int> data = {10, 20, 30, 40};
    int start = 0;

    vector<int> visited(graph.size(), 0);
    cout << R"(Graph [vertex(data)]
         0(10)
        /     \
    1(20)     2(30)
      |
    3(40)
)";
    cout << "DFS data: ";
    dfs(graph, data, start, visited);
    cout << '\n';
}
