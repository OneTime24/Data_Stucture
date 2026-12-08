
#include <iostream>
using namespace std;

class BST {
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

    Node* insert(Node *root, int val) {
        if (root == nullptr)
            return new Node(val);

        if (val < root->data)
            root->left = insert(root->left, val);
        else if (val > root->data)
            root->right = insert(root->right, val);

        return root;
    }

    void insert(int val) {
        root = insert(root, val);
    }

    void inorder(Node *root) {
        if (root == nullptr)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    Node* predecessor(Node *root) {
        Node *temp = root->left;

        while (temp->right != nullptr)
            temp = temp->right;

        return temp;
    }

    Node* remove(Node *root, int key) {
        if (root == nullptr)
            return nullptr;

        if (key < root->data) {
            root->left = remove(root->left, key);
        }
        else if (key > root->data) {
            root->right = remove(root->right, key);
        }
        else {
            // No left child
            if (root->left == nullptr) {
                Node *temp = root->right;
                delete root;
                return temp;
            }

            // No right child
            if (root->right == nullptr) {
                Node *temp = root->left;
                delete root;
                return temp;
            }

            // Two children: use predecessor
            Node *temp = predecessor(root);
            root->data = temp->data;
            root->left = remove(root->left, temp->data);
        }

        return root;
    }

    void remove(int key) {
        root = remove(root, key);
    }

    int height(Node *root) {
        if (root == nullptr)
            return -1;

        int l = height(root->left);
        int r = height(root->right);

        return 1 + max(l, r);
    }

    void searchPath(int key) {
        Node *temp = root;

        while (temp != nullptr) {
            cout << temp->data;

            if (temp->data == key) {
                cout << endl;
                return;
            }

            cout << " -> ";

            if (key < temp->data)
                temp = temp->left;
            else
                temp = temp->right;
        }

        cout << "Not Found\n";
    }
};

int main() {
    BST t;

    int arr[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++) {
        t.insert(arr[i]);
    }

    cout << "Inorder after insertion: ";
    t.inorder(t.root);

    t.remove(30);

    cout << "\nInorder after deletion: ";
    t.inorder(t.root);

    cout << "\nHeight: " << t.height(t.root);

    cout << "\nPath to 60: ";
    t.searchPath(60);

    return 0;
}
