

#include <iostream>
#include <algorithm>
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

class bst{

    public:



    node *root=nullptr;



    node* insert(node *root,int v){

        if(root==nullptr){
            return new node(v);
        }

        if(v<root->data){
            root->left=insert(root->left,v);
        }else 
        if(v>root->data){
            root->right=insert(root->right,v);
        }else{
            cout<<"Duplciated ignored..";
        }

    return root;
    }

    bool single_child(node *root){
        if(root==nullptr){
            return true;
        }
        
        if(root->left && root->right){
            return false;
        }


        return single_child(root->left) && single_child(root->right);
        
    }


    int height(node *root){

        if(root==nullptr){
            return -1;
        }

        int left=height(root->left);
        int right=height(root->right);

        return 1+max(left,right);
    }
};

int main(){

    node *root=nullptr;

    bst b1;
    root=b1.insert(root,10);

    root=b1.insert(root,20);

    root=b1.insert(root,5);

    root=b1.insert(root,25);

    root=b1.insert(root,15);


    root=b1.insert(root,7);

    root=b1.insert(root,2);


    if(b1.single_child(root)){
        cout<<"TRUE"<<endl;
    }else{
        cout<<"FALSE"<<endl;
    }
}