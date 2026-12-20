#include <iostream>
#include <string>
#include <queue>
using namespace std;

class node {
public:
    int rollNo;
    string name;
    float cgpa;
    node* left;
    node* right;

    node(int r, string n, float c) {
        rollNo = r;
        name = n;
        cgpa = c;
        left = nullptr;
        right = nullptr;
    }
};

node* insert(node* root, int r, string n, float c) {
    if (root == nullptr) {
        return new node(r, n, c);
    }

    if (r < root->rollNo) {
        root->left = insert(root->left, r, n, c);
    } else if (r > root->rollNo) {
        root->right = insert(root->right, r, n, c);
    }

    return root;
}

bool isPrime(int n) {
    if (n <= 1) {
        return false;
    }
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return false;
        }
    }
    return true;
}

void displayFiltered(node* root, float threshold) {
    if (root == nullptr) {
        return;
    }

    displayFiltered(root->left, threshold);

    if (root->cgpa > threshold && isPrime(root->rollNo)) {
        cout << root->rollNo << " - " << root->name << " (" << root->cgpa << ")" << endl;
    }

    displayFiltered(root->right, threshold);
}


void bfs(node* root) {
    if (root == nullptr) {
        return;
    }

    queue<node*> q;
    q.push(root);

    while (!q.empty()) {
        node* curr = q.front();
        q.pop();

        cout << curr->rollNo << " - " << curr->name << " (" << curr->cgpa << ")" << endl;

        if (curr->left != nullptr) {
            q.push(curr->left);
        }
        if (curr->right != nullptr) {
            q.push(curr->right);
        }
    }
}