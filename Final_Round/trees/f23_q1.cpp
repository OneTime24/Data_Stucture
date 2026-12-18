

#include <iostream>
using namespace std;

class node{

    public:
    int data;
    node *left;
    node *right;
};

bool isStrictlyBinary(node* root) {

    if (root == NULL)
        return true;

    if (root->left == NULL && root->right == NULL)
        return true;

    if (root->left != NULL && root->right != NULL)
        return isStrictlyBinary(root->left) &&
               isStrictlyBinary(root->right);

    return false;
}

int main(){

}