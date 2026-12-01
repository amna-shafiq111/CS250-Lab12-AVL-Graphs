// CS250 - Lab 12
// Task 2: Graph construction (adjacency list), BFS, DFS and cycle detection

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Graph {
    int n;                       // number of vertices
    vector<vector<int>> adj;     // adjacency list

public:
    Graph(int vertices) {
        n = vertices;
        adj.resize(n);
    }

    // undirected edge, returns false if the edge was not added
    bool addEdge(int u, int v) {
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "   vertex out of range, edge ignored" << endl;
            return false;
        }
        if (u == v) {
            cout << "   self loop " << u << "-" << v << " ignored" << endl;
            return false;
        }
        // don't allow the same edge twice, otherwise the cycle check gets confused
        if (find(adj[u].begin(), adj[u].end(), v) != adj[u].end()) {
            cout << "   edge " << u << "-" << v << " already exists, ignored" << endl;
            return false;
        }

        adj[u].push_back(v);
        adj[v].push_back(u);
        return true;
    }

    void printList() {
        cout << "\nAdjacency List:" << endl;
        for (int i = 0; i < n; i++) {
            cout << i << " -> ";
            for (int j = 0; j < (int)adj[i].size(); j++) {
                cout << adj[i][j];
                if (j != (int)adj[i].size() - 1) cout << ", ";
            }
            cout << endl;
        }
    }

    // ---------- BFS ----------
    void bfs(int start) {
        vector<bool> visited(n, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS order: ";
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            cout << cur << " ";

            for (int nb : adj[cur]) {
                if (!visited[nb]) {
                    visited[nb] = true;   // mark when pushing so a node is never queued twice
                    q.push(nb);
                }
            }
        }
        cout << endl;
    }

    // ---------- DFS ----------
    void dfsHelper(int u, vector<bool>& visited) {
        visited[u] = true;
        cout << u << " ";

        for (int nb : adj[u]) {
            if (!visited[nb])
                dfsHelper(nb, visited);
        }
    }

    void dfs(int start) {
        vector<bool> visited(n, false);
        cout << "DFS order: ";
        dfsHelper(start, visited);
        cout << endl;
    }

    // ---------- cycle detection (uses DFS) ----------
    // in an undirected graph, if we reach an already visited vertex
    // that is NOT the one we just came from, there must be a cycle
    bool cycleHelper(int u, int parent, vector<bool>& visited) {
        visited[u] = true;

        for (int nb : adj[u]) {
            if (!visited[nb]) {
                if (cycleHelper(nb, u, visited))
                    return true;
            }
            else if (nb != parent) {
                return true;
            }
        }
        return false;
    }

    bool hasCycle() {
        vector<bool> visited(n, false);

        // graph may be disconnected so try every component
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (cycleHelper(i, -1, visited))
                    return true;
            }
        }
        return false;
    }
};

int main() {
    int N, E;

    cout << "Enter number of vertices (N): ";
    cin >> N;
    cout << "Enter number of edges (E): ";
    cin >> E;

    if (N <= 0 || E < 0) {
        cout << "Invalid input." << endl;
        return 1;
    }

    Graph g(N);

    cout << "Enter " << E << " edges (u v), vertices are 0 to " << N - 1 << ":" << endl;
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        if (!g.addEdge(u, v)) {
            i--;   // wasn't a valid edge so ask for this one again
            cout << "   enter this edge again: ";
            if (!cin) return 1;   // input ran out
        }
    }

    g.printList();

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    if (start < 0 || start >= N) {
        cout << "Starting vertex is not in the graph." << endl;
        return 1;
    }

    cout << endl;
    g.bfs(start);
    g.dfs(start);

    cout << endl;
    if (g.hasCycle())
        cout << "Cycle Detected in Graph" << endl;
    else
        cout << "No Cycle Found in Graph" << endl;

    return 0;
}
