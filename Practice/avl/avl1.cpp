
#include <iostream>
#include <algorithm>
using namespace std;

class AVLTree {

    struct Node {
        int key;
        int height;
        Node* left;
        Node* right;

        Node(int k) {
            key = k;
            height = 1;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root = nullptr;

    // Get height of a node
    // If node is NULL, its height is 0
    int getHeight(Node* node) {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    // Balance Factor = Left Height - Right Height
    int getBalance(Node* node) {
        if (node == nullptr)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    // Update height after insertion, deletion or rotation
    void updateHeight(Node* node) {
        if (node == nullptr)
            return;

        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);

        node->height = 1 + max(leftHeight, rightHeight);
    }


    // RIGHT ROTATION (LL CASE)
    Node* rightRotate(Node* y) {

        Node* x = y->left;
        Node* temp = x->right;

        // Perform rotation
        x->right = y;
        y->left = temp;

        // Update heights (lower node first)
        updateHeight(y);
        updateHeight(x);

        return x;
    }


    // LEFT ROTATION (RR CASE)
    Node* leftRotate(Node* x) {

        Node* y = x->right;
        Node* temp = y->left;

        // Perform rotation
        y->left = x;
        x->right = temp;

        // Update heights (lower node first)
        updateHeight(x);
        updateHeight(y);

        return y;
    }


    // INSERTION
    Node* insert(Node* node, int key) {

        // Step 1: Normal BST insertion
        if (node == nullptr)
            return new Node(key);

        if (key < node->key) {
            node->left = insert(node->left, key);
        }
        else if (key > node->key) {
            node->right = insert(node->right, key);
        }
        else {
            return node;  // Duplicate values not allowed
        }


        // Step 2: Update height
        updateHeight(node);


        // Step 3: Calculate balance factor
        int bf = getBalance(node);


        // Step 4: Check all four imbalance cases

        // LL CASE
        if (bf > 1 && key < node->left->key) {
            return rightRotate(node);
        }

        // RR CASE
        if (bf < -1 && key > node->right->key) {
            return leftRotate(node);
        }

        // LR CASE
        if (bf > 1 && key > node->left->key) {

            node->left = leftRotate(node->left);

            return rightRotate(node);
        }

        // RL CASE
        if (bf < -1 && key < node->right->key) {

            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        // No rotation required
        return node;
    }


    // FIND SMALLEST NODE IN RIGHT SUBTREE
    Node* minValueNode(Node* node) {

        Node* current = node;

        while (current->left != nullptr) {
            current = current->left;
        }

        return current;
    }


    // DELETION
    Node* deleteNode(Node* node, int key) {

        // Step 1: Find the node
        if (node == nullptr)
            return node;

        if (key < node->key) {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->key) {
            node->right = deleteNode(node->right, key);
        }

        else {

            // Step 2: Node found

            // CASE 1: No child or only one child
            if (node->left == nullptr || node->right == nullptr) {

                Node* temp;

                if (node->left != nullptr)
                    temp = node->left;
                else
                    temp = node->right;

                // No children
                if (temp == nullptr) {
                    delete node;
                    node = nullptr;
                }

                // One child
                else {
                    *node = *temp;
                    delete temp;
                }
            }

            // CASE 2: Node has two children
            else {

                // Find inorder successor
                Node* temp = minValueNode(node->right);

                // Copy successor's value
                node->key = temp->key;

                // Delete successor from right subtree
                node->right = deleteNode(node->right, temp->key);
            }
        }


        // If node was deleted, return NULL
        if (node == nullptr)
            return node;


        // Step 3: Update height
        updateHeight(node);


        // Step 4: Calculate balance factor
        int bf = getBalance(node);


        // Step 5: Fix imbalance after deletion

        // LL CASE
        if (bf > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        // LR CASE
        if (bf > 1 && getBalance(node->left) < 0) {

            node->left = leftRotate(node->left);

            return rightRotate(node);
        }

        // RR CASE
        if (bf < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        // RL CASE
        if (bf < -1 && getBalance(node->right) > 0) {

            node->right = rightRotate(node->right);

            return leftRotate(node);
        }

        return node;
    }


    // SEARCHING
    bool search(Node* node, int key) {

        if (node == nullptr)
            return false;

        if (node->key == key)
            return true;

        if (key < node->key)
            return search(node->left, key);

        return search(node->right, key);
    }


    // INORDER TRAVERSAL
    void inorder(Node* node) {

        if (node == nullptr)
            return;

        inorder(node->left);

        cout << node->key << " ";

        inorder(node->right);
    }


    // PREORDER TRAVERSAL
    void preorder(Node* node) {

        if (node == nullptr)
            return;

        cout << node->key << " ";

        preorder(node->left);

        preorder(node->right);
    }


public:

    // Public functions called from main()

    void insert(int key) {
        root = insert(root, key);
    }

    void remove(int key) {
        root = deleteNode(root, key);
    }

    bool search(int key) {
        return search(root, key);
    }

    void printInorder() {
        inorder(root);
        cout << endl;
    }

    void printPreorder() {
        preorder(root);
        cout << endl;
    }

    int rootKey() {
        if (root == nullptr)
            return -1;

        return root->key;
    }

    int treeHeight() {
        return getHeight(root);
    }
};


int main() {

    AVLTree t;

    int keys[] = {10, 20, 30, 40, 50, 25};

    // Insert values
    for (int k : keys) {
        t.insert(k);
    }

    cout << "Inorder: ";
    t.printInorder();

    cout << "Preorder: ";
    t.printPreorder();

    cout << "Root: " << t.rootKey();
    cout << ", Height: " << t.treeHeight() << endl;

    cout << "Search 25: ";

    if (t.search(25))
        cout << "Found";
    else
        cout << "Not found";

    cout << endl;

    cout << "Search 99: ";

    if (t.search(99))
        cout << "Found";
    else
        cout << "Not found";

    cout << endl;


    // Test deletion
    AVLTree t2;

    int keys2[] = {10, 20, 30, 40, 50};

    for (int k : keys2) {
        t2.insert(k);
    }

    t2.remove(10);

    cout << "After deleting 10:" << endl;

    cout << "Preorder: ";
    t2.printPreorder();

    cout << "Inorder: ";
    t2.printInorder();

    return 0;
}
