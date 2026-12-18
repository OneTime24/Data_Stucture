#include <iostream>
#include <climits>

using namespace std;

class node{

    public:
    int info;
    node *left;
    node *right;
};

void printPathsHelper(node* root, int path[], int pathLen) {
    if (root == NULL) return;

    // Append current node to path
    path[pathLen] = root->info;
    pathLen++;

    // If leaf node -> print the path
    if (root->left == NULL && root->right == NULL) {
        cout << "[";
        for (int i = 0; i < pathLen; i++) {
            cout << path[i] << (i + 1 < pathLen ? ", " : "");
        }
        cout << "]\n";
        return;
    }

    printPathsHelper(root->left, path, pathLen);
    printPathsHelper(root->right, path, pathLen);
}

void printAllPaths(node* root) {
    int path[1000];
    printPathsHelper(root, path, 0);
}


int main(){
    
}