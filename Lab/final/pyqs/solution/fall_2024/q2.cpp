
#include <iostream>
#include <queue>
using namespace std;

class MaxHeap {
public:
    struct Node {
        int data;
        Node *left, *right;

        Node(int val) {
            data = val;
            left = right = nullptr;
        }
    };

    Node *root = nullptr;

    void insert(int val) {
        Node *newNode = new Node(val);

        if (root == nullptr) {
            root = newNode;
            return;
        }

        queue<Node*> q;
        q.push(root);

        // Find the next available position
        while (!q.empty()) {
            Node *temp = q.front();
            q.pop();

            if (temp->left == nullptr) {
                temp->left = newNode;
                break;
            }
            else {
                q.push(temp->left);
            }

            if (temp->right == nullptr) {
                temp->right = newNode;
                break;
            }
            else {
                q.push(temp->right);
            }
        }

        // Restore MaxHeap property
        int child = newNode->data;
        Node *current = root;

        queue<Node*> nodes;
        nodes.push(root);

        // Find the parent of the inserted node
        while (!nodes.empty()) {
            Node *temp = nodes.front();
            nodes.pop();

            if (temp->left == newNode || temp->right == newNode) {
                while (temp != nullptr && child > temp->data) {
                    int t = temp->data;
                    temp->data = child;
                    child = t;

                    // Find the parent of temp
                    Node *parent = nullptr;
                    queue<Node*> q2;
                    q2.push(root);

                    while (!q2.empty()) {
                        Node *n = q2.front();
                        q2.pop();

                        if (n->left == temp || n->right == temp) {
                            parent = n;
                            break;
                        }

                        if (n->left) q2.push(n->left);
                        if (n->right) q2.push(n->right);
                    }

                    temp = parent;
                }
                break;
            }

            if (temp->left) nodes.push(temp->left);
            if (temp->right) nodes.push(temp->right);
        }
    }

    void display() {
        if (root == nullptr) return;

        queue<Node*> q;
        q.push(root);

        while (!q.empty()) {
            Node *temp = q.front();
            q.pop();

            cout << temp->data << " ";

            if (temp->left) q.push(temp->left);
            if (temp->right) q.push(temp->right);
        }
    }
};

int main() {
    MaxHeap h;

    h.insert(40);
    h.insert(20);
    h.insert(30);
    h.insert(10);
    h.insert(50);

    cout << "MaxHeap: ";
    h.display();

    return 0;
}
