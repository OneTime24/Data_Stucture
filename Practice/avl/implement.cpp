

#include <iostream>
#include <algorithm>

using namespace std;






class AVL{

    public:
    struct node{
    int data;
    int height;
    node *left;
    node *right;

    node(int val){
        data=val;
        height=1;
        left=nullptr;
        right=nullptr;

    }
};


    node *root=nullptr;

   

    void remove(int key){
    root=deleteNode(root,key);
}

    int getHeight(node *n){

        if (n==nullptr){
            return 0;
        }


        return n->height;
    }

    int getBalance(node *n){

        if(n==nullptr){
            return 0;
        }

        return getHeight(n->left)- getHeight(n->right);
    }


    void updateHeight(node *n){

        if(n==nullptr){
            return ;
        }

        int left=getHeight(n->left);
        int right=getHeight(n->right);

        n->height= 1 + max(left,right);

    }

    node *rightRotate(node *y){

        node *x=y->left;
        node *tmp=x->right;

        x->right=y;

        y->left=tmp;


        updateHeight(y);
        updateHeight(x);

        return x;
    }


    node *leftRotate(node *x){      //RR
        node *y=x->right;
        node *tmp=y->left;

        y->left=x;
        x->right=tmp;


        updateHeight(x);
        updateHeight(y);


        return y;
    }



    node *insert(node *root, int key){

        if(root==nullptr){
            return new node(key);
        }

        if(key<root->data){
            root->left=insert(root->left,key);
        }else if(key>root->data){
            root->right=insert(root->right,key);
        }else{
            return root;    //duplocate
        }



        updateHeight(root);

        int bf=getBalance(root);


        if(bf>1 && key<root->left->data){           //LL
            return rightRotate(root); 
        }


        if(bf<-1 && key>root->right->data){         //RR
            return leftRotate(root);
        }


        if(bf>1 && key>root->left->data){           //LR
            root->left=leftRotate(root->left);
            return rightRotate(root);
        }

        
        if(bf<-1 && key<root->right->data){          //RL
            root->right=rightRotate(root->right);
            return leftRotate(root);
        }


        return root;

    }

    node *minvalNode(node *root){           //inorder successor

    
        while(root->left!=nullptr){

            root=root->left;
        }
        return root;
    }


    node *deleteNode(node *root, int key){

        if(root==nullptr){
            return root;
        }

        // Find the node
        if(key<root->data){
            root->left=deleteNode(root->left,key);
        }
        else if(key>root->data){
            root->right=deleteNode(root->right,key);
        }

        // Node found
        else{

            // No children
            if(root->left==nullptr && root->right==nullptr){

                delete root;
                root=nullptr;
            }

            // One child
            else if(root->left==nullptr || root->right==nullptr){

                node *tmp;

                if(root->left!=nullptr){
                    tmp=root->left;
                }
                else{
                    tmp=root->right;
                }

                node *old=root;
                root=tmp;

                delete old;
            }

            // Two children
            else{

                node *inorder=minvalNode(root->right);

                root->data=inorder->data;

                root->right=deleteNode(root->right,inorder->data);
            }
        }

        // Check if node still exists
        if(root==nullptr){
            return root;
        }

        // Update height
        updateHeight(root);

        // Calculate balance factor
        int bf=getBalance(root);


        // LL CASE
        if(bf>1 && getBalance(root->left)>=0){
            return rightRotate(root);
        }

        // LR CASE
        if(bf>1 && getBalance(root->left)<0){

            root->left=leftRotate(root->left);

            return rightRotate(root);
        }

        // RR CASE
        if(bf<-1 && getBalance(root->right)<=0){
            return leftRotate(root);
        }

        // RL CASE
        if(bf<-1 && getBalance(root->right)>0){

            root->right=rightRotate(root->right);

            return leftRotate(root);
        }

        return root;
    }   
    
    bool search(node *root, int key){
        if(root==nullptr){
            return false;
        }

        if(root->data==key){
            return true;
        }

        if(key<root->data){
            return search(root->left,key);
        }

        return search(root->right,key);
    }

    void inorder(node *root){

        if(root==nullptr){
            return;
        }

        inorder(root->left);
        cout<<root->data<<" ";
        inorder(root->right);
    }
};

int main() {

    AVL t1;

    cout << "\n--- INSERTION TEST ---\n";

    int arr[] = {10, 20, 30, 40, 50, 25};

    for (int i : arr) {
        t1.root = t1.insert(t1.root, i);
    }

    cout << "Inorder: ";
    t1.inorder(t1.root);


    cout << "\n\n--- SEARCH TEST ---\n";

    cout << "Search 30: ";
    cout << (t1.search(t1.root, 30) ? "Found" : "Not Found") << endl;

    cout << "Search 100: ";
    cout << (t1.search(t1.root, 100) ? "Found" : "Not Found") << endl;


    cout << "\n--- DELETE TEST ---\n";

    t1.remove(25);
    cout << "After deleting 25: ";
    t1.inorder(t1.root);

    t1.remove(40);
    cout << "\nAfter deleting 40: ";
    t1.inorder(t1.root);

    t1.remove(30);
    cout << "\nAfter deleting 30: ";
    t1.inorder(t1.root);

    t1.remove(20);
    cout << "\nAfter deleting 20: ";
    t1.inorder(t1.root);

    cout<<endl;
    return 0;
}