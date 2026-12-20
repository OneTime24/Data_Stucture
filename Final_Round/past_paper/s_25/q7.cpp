#include <iostream>
using namespace std;

// ---------- Part 1: Min-Heap (0-based formulas) ----------
class MinHeap {
private:
    int Arrays[100];
    int size;

public:
    MinHeap(int arr[], int n) {
        size = n;
        for (int i = 0; i < n; i++) {
            Arrays[i] = arr[i];
        }
    }

    void decrease_key(int i, int key) {
        if (i < 0 || i >= size) {
            cout << "Invalid index" << endl;
            return;
        }

        if (key >= Arrays[i]) {
            cout << "New value is not smaller" << endl;
            return;
        }

        Arrays[i] = key;

        // Parent = (i - 1) / 2
        while (i > 0 && Arrays[(i - 1) / 2] > Arrays[i]) {
            int tmp = Arrays[i];
            Arrays[i] = Arrays[(i - 1) / 2];
            Arrays[(i - 1) / 2] = tmp;

            i = (i - 1) / 2;
        }
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << Arrays[i] << " ";
        }
        cout << endl;
    }
};

// ---------- Part 2: BST with Balance Factor & Root Rotation ----------
class node {
public:
    int data;
    node* left;
    node* right;

    node(int v) {
        data = v;
        left = nullptr;
        right = nullptr;
    }
};

class tree {
private:
    node* root;

public:
    tree() {
        root = nullptr;
    }

    node* insert(node* root, int key) {
        if (root == nullptr) {
            return new node(key);
        }

        if (key < root->data) {
            root->left = insert(root->left, key);
        } else if (key > root->data) {
            root->right = insert(root->right, key);
        }

        return root;
    }

    void insert(int key) {
        root = insert(root, key);
    }

    int getHeight(node* root) {
        if (root == nullptr) {
            return -1;
        }

        int lhs = getHeight(root->left);
        int rhs = getHeight(root->right);

        if (lhs > rhs) {
            return 1 + lhs;
        } else {
            return 1 + rhs;
        }
    }

    int getBalance(node* root) {
        if (root == nullptr) {
            return 0;
        }
        return getHeight(root->left) - getHeight(root->right);
    }

    void displayWithBF(node* root) {
        if (root == nullptr) {
            return;
        }

        cout << "Node " << root->data << " (BF: " << getBalance(root) << ")" << endl;
        displayWithBF(root->left);
        displayWithBF(root->right);
    }

    void displayWithBF() {
        displayWithBF(root);
    }

    // Left rotation on only the root node
    void rotateRootLeft() {
        if (root == nullptr || root->right == nullptr) {
            return;
        }

        node* x = root;
        node* y = x->right;
        node* t2 = y->left;

        y->left = x;
        x->right = t2;

        root = y;
    }
};

int main() {
    int Arrays[] = {10, 20, 30, 40, 50, 60, 70, 80};
    int n = 8;

    // Min-Heap test
    MinHeap h1(Arrays, n);
    cout << "Original Min-Heap: ";
    h1.display();

    h1.decrease_key(7, 5); // Decrease 80 at index 7 to 5
    cout << "After decrease_key(7, 5): ";
    h1.display();

    // BST & Root Rotation test
    tree t1;
    for (int i = 0; i < n; i++) {
        t1.insert(Arrays[i]);
    }

    cout << "\nBST Balance Factors (Before Rotation):" << endl;
    t1.displayWithBF();

    t1.rotateRootLeft();

    cout << "\nBST Balance Factors (After Left Rotation on Root):" << endl;
    t1.displayWithBF();

    return 0;
}