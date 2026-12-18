
#include <iostream>
#include <climits>

using namespace std;

class node{

    public:
    int info;
    node *left;
    node *right;
};

bool exists(node* root, int val) {
    if (root == NULL) 
        return false;
    if (root->info == val) 
        return true;
    return (val < root->info) ? exists(root->left, val) : exists(root->right, val);
}

int findDCAHelper(node* root, int n1, int n2) {
    if (root == NULL) 
        return -1;

    // Both values are smaller -> DCA is in left subtree
    if (n1 < root->info && n2 < root->info)
        return findDCAHelper(root->left, n1, n2);

    // Both values are greater -> DCA is in right subtree
    if (n1 > root->info && n2 > root->info)
        return findDCAHelper(root->right, n1, n2);

    // Split point (or one equals root) -> this is the DCA
    return root->info;
}

int findDCA(node* root, int n1, int n2) {
    if (!exists(root, n1) || !exists(root, n2))
        return -1;
    return findDCAHelper(root, n1, n2);
}

int main(){

}