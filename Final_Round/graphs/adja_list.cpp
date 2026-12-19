

#include <iostream>

#include <queue>

using namespace std;

// Node for storing an edge
struct EdgeNode {
    int dest;
    EdgeNode* next;

    EdgeNode(int d) {
        dest = d;
        next = NULL;
    }
};

// Node for storing a vertex
struct VertexNode {
    int data;
    EdgeNode* edgeHead;
    VertexNode* next;
    bool visited;

    VertexNode(int val) {
        data = val;
        edgeHead = NULL;
        next = NULL;
        visited = false;
    }
};

class Graph {
    VertexNode* head;

    // Find a vertex
    VertexNode* findVertex(int val) {
        VertexNode* curr = head;

        while (curr != NULL) {
            if (curr->data == val)
                return curr;

            curr = curr->next;
        }

        return NULL;
    }

    // Recursive DFS helper
    void DFSHelper(VertexNode* v) {
        v->visited = true;
        cout << v->data << " ";

        EdgeNode* e = v->edgeHead;

        while (e != NULL) {
            VertexNode* neighbor = findVertex(e->dest);

            if (neighbor != NULL && !neighbor->visited) {
                DFSHelper(neighbor);
            }

            e = e->next;
        }
    }

public:

    Graph() {
        head = NULL;
    }

    // Insert a new vertex
    void Insert_Node(int val) {
        if (findVertex(val) != NULL)
            return;

        VertexNode* newV = new VertexNode(val);

        if (head == NULL) {
            head = newV;
            return;
        }

        VertexNode* curr = head;

        while (curr->next != NULL) {
            curr = curr->next;
        }

        curr->next = newV;
    }

    // Insert a directed edge
    void Insert_Edge(int src, int dest) {
        VertexNode* sNode = findVertex(src);
        VertexNode* dNode = findVertex(dest);

        if (sNode == NULL || dNode == NULL)
            return;

        // Avoid duplicate edges
        EdgeNode* curr = sNode->edgeHead;

        while (curr != NULL) {
            if (curr->dest == dest)
                return;

            curr = curr->next;
        }

        EdgeNode* newEdge = new EdgeNode(dest);

        if (sNode->edgeHead == NULL) {
            sNode->edgeHead = newEdge;
        }
        else {
            curr = sNode->edgeHead;

            while (curr->next != NULL) {
                curr = curr->next;
            }

            curr->next = newEdge;
        }
    }

    // Display adjacency list
    void display() {
        VertexNode* curr = head;

        cout << "\nAdjacency List:\n";

        while (curr != NULL) {
            cout << curr->data << " -> ";

            EdgeNode* e = curr->edgeHead;

            while (e != NULL) {
                cout << e->dest << " -> ";
                e = e->next;
            }

            cout << "NULL\n";

            curr = curr->next;
        }
    }

    // Calculate in-degree and out-degree
    void degrees() {
        VertexNode* v = head;

        cout << "\nDegrees:\n";

        while (v != NULL) {
            int in = 0;
            int out = 0;

            // Count outgoing edges
            EdgeNode* e = v->edgeHead;

            while (e != NULL) {
                out++;
                e = e->next;
            }

            // Count incoming edges
            VertexNode* curr = head;

            while (curr != NULL) {
                e = curr->edgeHead;

                while (e != NULL) {
                    if (e->dest == v->data)
                        in++;

                    e = e->next;
                }

                curr = curr->next;
            }

            cout << v->data
                 << " -> In: " << in
                 << ", Out: " << out << endl;

            v = v->next;
        }
    }

    // Breadth First Search
    void BFS(int start) {
        VertexNode* s = findVertex(start);

        if (s == NULL)
            return;

        queue<VertexNode*> q;

        // Reset visited status
        VertexNode* curr = head;

        while (curr != NULL) {
            curr->visited = false;
            curr = curr->next;
        }

        s->visited = true;
        q.push(s);

        cout << "\nBFS: ";

        while (!q.empty()) {
            VertexNode* v = q.front();
            q.pop();

            cout << v->data << " ";

            EdgeNode* e = v->edgeHead;

            while (e != NULL) {
                VertexNode* neighbor = findVertex(e->dest);

                if (neighbor != NULL && !neighbor->visited) {
                    neighbor->visited = true;
                    q.push(neighbor);
                }

                e = e->next;
            }
        }

        cout << endl;
    }

    // Depth First Search
    void DFS(int start) {
        VertexNode* s = findVertex(start);

        if (s == NULL)
            return;

        VertexNode* curr = head;

        while (curr != NULL) {
            curr->visited = false;
            curr = curr->next;
        }

        cout << "\nDFS: ";

        DFSHelper(s);

        cout << endl;
    }
};
