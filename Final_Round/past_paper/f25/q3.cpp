

#include <iostream>
using namespace std;

struct node {
    int data;
    node* left;
    node* right;

    node(int val) {
        data = val;
        left = right = nullptr;
    }
};



int total_nodes(node* root) {

    if (root == NULL)
        return 0;

    return 1 + total_nodes(root->left)
             + total_nodes(root->right);
}


void findMiddleHelper(node* root, int& count, int mid1, int mid2) {

    if (root == NULL)
        return;

    findMiddleHelper(root->left, count, mid1, mid2);

    count++;

    if (count == mid1 || count == mid2)
        cout << root->data << " ";

    findMiddleHelper(root->right, count, mid1, mid2);
}


void findMiddle(node* root) {

    if (root == NULL) {
        cout << "Empty tree";
        return;
    }

    int n = total_nodes(root);

    int mid1 = (n + 1) / 2;
    int mid2 = (n + 2) / 2;

    int count = 0;

    findMiddleHelper(root, count, mid1, mid2);
}


int main() {
    node* root = new node(8);
    root->left = new node(4);
    root->right = new node(12);
    root->left->left = new node(2);
    root->left->right = new node(6);
    root->right->left = new node(10);
    root->right->right = new node(14);

    findMiddle(root);

    return 0;
}