#include <iostream>
using namespace std;


class node{

    public:

    int data;
    node *left;
    node *right;


    node(int v){
        data=v;
        left=nullptr;
        right=nullptr;
    }
};


class tree{

    public:


    node* insert(node *root, int v){

        if(root==nullptr){
            return new node(v);
           
        }   

        if(v<root->data){
            root->left=insert(root->left,v);
        }else
        if(v>root->data){
            root->right=insert(root->right,v);
        }else{
            cout<<"Duplicates ignore...";
        }

        return root;
    }

    void inordertraverse(node *root){

        if(root==nullptr){
            return ;
        }

        inordertraverse(root->left);
        cout<<root->data<<" ";
        inordertraverse(root->right);

    }

    bool isStrict(node *root){

    if(root == nullptr){
        return true;
    }

    // Leaf node: 0 children
    if(root->left == nullptr && root->right == nullptr){
        return true;
    }

    // Exactly one child
    if(root->left == nullptr || root->right == nullptr){
        return false;
    }

    return isStrict(root->left) && isStrict(root->right);
}
};

int main(){



    node *root=nullptr;

    tree t1;
    root=t1.insert(root,50);
    root=t1.insert(root,60);
    root=t1.insert(root,30);
    root=t1.insert(root,90);

    t1.inordertraverse(root);

}