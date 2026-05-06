#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

vector<vector<int>> adj = {{1, 2}, {0, 2}, {1, 0}};
bool visited[50] = {false};

void dfs(int node) {
    bool alreadyVisited;

    #pragma omp critical
    {
        alreadyVisited = visited[node];
        if (!visited[node]) {
            visited[node] = true;
            cout << node << " ";
        }
    }

    if (alreadyVisited) return;

    for (int i = 0; i < adj[node].size(); i++) {
        int next_node = adj[node][i];

        #pragma omp task
        dfs(next_node);
    }
}

int main() {
    #pragma omp parallel
    {
        #pragma omp single
        dfs(0);
    }
    cout << endl;
    return 0;
}
