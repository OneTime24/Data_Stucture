
#include <iostream>
#include <algorithm>
using namespace std;

struct node {
    int data;
    node* left;
    node* right;

    node(int x) {
        data = x;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
    node* root;

    void inorder(node* root) {
        if (root == nullptr) {
            return;
        }

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    void preorder(node* root) {
        if (root == nullptr) {
            return;
        }

        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }

    void postorder(node* root) {
        if (root == nullptr) {
            return;
        }

        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }

    node* insert(node* root, int x) {
        if (root == nullptr) {
            return new node(x);
        }

        if (x < root->data) {
            root->left = insert(root->left, x);
        }
        else if (x > root->data) {
            root->right = insert(root->right, x);
        }

        return root;
    }

    bool search(node* root, int x) {
        if (root == nullptr) {
            return false;
        }

        if (root->data == x) {
            return true;
        }

        if (x < root->data) {
            return search(root->left, x);
        }

        return search(root->right, x);
    }

    int countNodes(node* root) {
        if (root == nullptr) {
            return 0;
        }

        return 1 + countNodes(root->left)
                 + countNodes(root->right);
    }

    int height(node* root) {
        if (root == nullptr) {
            return -1;
        }

        int left = height(root->left);
        int right = height(root->right);

        return 1 + max(left, right);
    }

    int findMin(node* root) {
        if (root == nullptr) {
            return -1;
        }

        while (root->left != nullptr) {
            root = root->left;
        }

        return root->data;
    }

    int findMax(node* root) {
        if (root == nullptr) {
            return -1;
        }

        while (root->right != nullptr) {
            root = root->right;
        }

        return root->data;
    }

    node* findSuccessor(node* root) {
        while (root->left != nullptr) {
            root = root->left;
        }

        return root;
    }

    node* deleteNode(node* root, int x) {
        if (root == nullptr) {
            return nullptr;
        }

        if (x < root->data) {
            root->left = deleteNode(root->left, x);
        }
        else if (x > root->data) {
            root->right = deleteNode(root->right, x);
        }
        else {
            if (root->left == nullptr &&
                root->right == nullptr) {

                delete root;
                return nullptr;
            }

            else if (root->left == nullptr) {
                node* temp = root->right;
                delete root;
                return temp;
            }

            else if (root->right == nullptr) {
                node* temp = root->left;
                delete root;
                return temp;
            }

            else {
                node* temp = findSuccessor(root->right);

                root->data = temp->data;

                root->right = deleteNode(root->right, temp->data);
            }
        }

        return root;
    }

public:
    BST() {
        root = nullptr;
    }

    void insert(int x) {
        root = insert(root, x);
    }

    void search(int x) {
        if (search(root, x)) {
            cout << "Found\n";
        }
        else {
            cout << "Not Found\n";
        }
    }

    void remove(int x) {
        root = deleteNode(root, x);
    }

    void displayInorder() {
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        postorder(root);
        cout << endl;
    }

    void displayInfo() {
        cout << "Total nodes: " << countNodes(root) << endl;
        cout << "Height: " << height(root) << endl;

        if (root != nullptr) {
            cout << "Minimum: " << findMin(root) << endl;
            cout << "Maximum: " << findMax(root) << endl;
        }
    }
};

int main() {
    BST tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    cout << "Inorder: ";
    tree.displayInorder();

    cout << "Preorder: ";
    tree.displayPreorder();

    cout << "Postorder: ";
    tree.displayPostorder();

    tree.search(60);

    tree.displayInfo();

    tree.remove(50);

    cout << "After deleting 50: ";
    tree.displayInorder();

    return 0;
}
