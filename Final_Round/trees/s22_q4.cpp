
#include <iostream>
#include <climits>

using namespace std;

class node{

    public:
    int info;
    node *left;
    node *right;
};

int findMax(node* root) {
    if (root == NULL) return INT_MIN; // or a very small sentinel like -999999

    int maxVal = root->info;
    int leftMax = findMax(root->left);
    int rightMax = findMax(root->right);

    if (leftMax > maxVal) maxVal = leftMax;
    if (rightMax > maxVal) maxVal = rightMax;

    return maxVal;
}

int main(){

}