#include <iostream>
#include <climits>

using namespace std;

class node{

    public:
    int info;
    node *left;
    node *right;
};


int countAtLevel(node* root, int target) {
    if (root == NULL) return 0;
    if (target == 0) return 1;
    return countAtLevel(root->left, target - 1) +
           countAtLevel(root->right, target - 1);
};

int getHeight(node* root) {
    if (root == NULL) return 0;
    int lh = getHeight(root->left);
    int rh = getHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

bool isAVL(node* root) {
    if (root == NULL) return true;
    int bf = getHeight(root->left) - getHeight(root->right);
    if (bf < -1 || bf > 1) return false;
    return isAVL(root->left) && isAVL(root->right);
}

// (To get countUnbalancedNodes(root) instead: return ((bf < -1 || bf > 1) ? 1 : 0) 
// + countUnbalancedNodes(root->left) + countUnbalancedNodes(root->right);
int main(){

}