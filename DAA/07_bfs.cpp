#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void bfs(const vector<vector<int>>& graph, const vector<int>& data, int start) {
    vector<int> visited(graph.size(), 0);
    queue<int> pending;

    // Mark each vertex when enqueuing so it is added only once.
    visited[start] = 1;
    pending.push(start);
    while (!pending.empty()) {
        int vertex = pending.front();
        pending.pop();
        cout << data[vertex] << ' ';
        for (int i = 0; i < static_cast<int>(graph[vertex].size()); i++) {
            int neighbor = graph[vertex][i];
            if (!visited[neighbor]) {
                visited[neighbor] = 1;
                pending.push(neighbor);
            }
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

    cout << R"(Graph [vertex(data)]
         0(10)
        /     \
    1(20)     2(30)
      |
    3(40)
)";
    cout << "BFS data: ";
    bfs(graph, data, start);
    cout << '\n';
}
