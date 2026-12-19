
#include <iostream>
#include <vector>

#include <queue>
using namespace std;

class Graph {
    vector<int> vertices;
    vector<vector<int>> adj;

    int getIndex(int v) {
        for (int i = 0; i < vertices.size(); i++) {
            if (vertices[i] == v)
                return i;
        }
        return -1;
    }

    void DFSHelper(int index, vector<bool>& visited) {
        visited[index] = true;

        cout << vertices[index] << " ";

        for (int i = 0; i < vertices.size(); i++) {
            if (adj[index][i] == 1 && !visited[i]) {
                DFSHelper(i, visited);
            }
        }
    }

public:

    Graph() {}

    // Add a new vertex
    void addVertex(int v) {
        if (getIndex(v) != -1)
            return;

        vertices.push_back(v);

        // Add a new column to existing rows
        for (int i = 0; i < adj.size(); i++) {
            adj[i].push_back(0);
        }

        // Add a new row
        vector<int> newRow(vertices.size(), 0);
        adj.push_back(newRow);
    }

    // Add a directed edge
    void addEdge(int src, int dest) {
        int s = getIndex(src);
        int d = getIndex(dest);

        if (s == -1 || d == -1)
            return;

        adj[s][d] = 1;
    }

    // Display adjacency matrix
    void display() {
        cout << "\nAdjacency Matrix:\n\n";

        cout << "  ";
        for (int v : vertices)
            cout << v << " ";

        cout << endl;

        for (int i = 0; i < adj.size(); i++) {
            cout << vertices[i] << " ";

            for (int j = 0; j < adj[i].size(); j++) {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    // Calculate in-degree and out-degree
    void degrees() {
        cout << "\nDegrees:\n";

        for (int i = 0; i < vertices.size(); i++) {
            int in = 0;
            int out = 0;

            // Sum of row = Out-degree
            for (int j = 0; j < vertices.size(); j++) {
                out += adj[i][j];
            }

            // Sum of column = In-degree
            for (int j = 0; j < vertices.size(); j++) {
                in += adj[j][i];
            }

            cout << vertices[i]
                 << " -> In: " << in
                 << ", Out: " << out << endl;
        }
    }

    // Breadth First Search
    void BFS(int start) {
        int s = getIndex(start);

        if (s == -1)
            return;

        vector<bool> visited(vertices.size(), false);
        queue<int> q;

        visited[s] = true;
        q.push(s);

        cout << "\nBFS: ";

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << vertices[current] << " ";

            for (int i = 0; i < vertices.size(); i++) {
                if (adj[current][i] == 1 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }

        cout << endl;
    }

    // Depth First Search
    void DFS(int start) {
        int s = getIndex(start);

        if (s == -1)
            return;

        vector<bool> visited(vertices.size(), false);

        cout << "\nDFS: ";

        DFSHelper(s, visited);

        cout << endl;
    }
};

int main() {
    Graph g;

    // Add vertices
    g.addVertex(1);
    g.addVertex(2);
    g.addVertex(3);
    g.addVertex(4);
    g.addVertex(5);

    // Add directed edges
    g.addEdge(1, 2);
    g.addEdge(1, 4);
    g.addEdge(2, 3);
    g.addEdge(4, 3);
    g.addEdge(3, 5);
    g.addEdge(5, 2);

    g.display();

    g.degrees();

    g.BFS(1);
    g.DFS(1);

    return 0;
}
