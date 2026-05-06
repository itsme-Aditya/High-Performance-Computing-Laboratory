#include <iostream>
#include <vector>
#include<queue>
#include <omp.h>
using namespace std;

vector<vector<int>> adj = {{1, 2}, {0, 2}, {1, 0}};
bool visited[50] = {false};

void bfs(int node) {
    queue<int> q;
    visited[node] = true;

    q.push(node);

    while (!q.empty()) {
        int curr_node = q.front();
        q.pop();

        cout << curr_node << " ";

        #pragma omp parallel for shared(adj, visited, q)
        for (int i = 0; i < adj[curr_node].size(); i++) {
            int next_node = adj[curr_node][i];
            #pragma omp critical
            {
                if (!visited[next_node]) {
                    visited[next_node] = true;
                    q.push(next_node);
                }
            }
        }
    }
}

int main() {
    bfs(0);
    return 0;
}
