#include <iostream>
#include <string>
#include <algorithm>
#include <queue>

using namespace std;

class node{ // one student record, also a tree node

    public:
    string name;
    int roll;
    int height;
    node *left;
    node *right;

    node(string s, int r){
        name=s;
        roll=r;
        left=nullptr;
        right=nullptr;
        height=1;
    }
};

class AVL{ // BST that rebalances itself using rotations

    public:

    int getHeight(node *root){
        if(root==nullptr){

            return 0;

        }
        return root->height;
    }


    int getBalance(node *root){ // left height minus right height, must stay in -1..1
        if(root==nullptr){

            return 0;

        }
        return getHeight(root->left)-getHeight(root->right);
    }


    void updateheight(node *root){ // height = 1 + taller child
        if(root==nullptr) return;
        int left=getHeight(root->left);
        int right=getHeight(root->right);
        root->height=1+max(left,right);
    }


    node *rotateleft(node *x){ // right child moves up (fixes RR)
        node *y=x->right;
        node *tmp=y->left;
        y->left=x;
        x->right=tmp;
        updateheight(x);
        updateheight(y);
        return y;
    }


    node *rotateright(node *y){ // left child moves up (fixes LL)
        node *x=y->left;
        node *tmp=x->right;
        x->right=y;
        y->left=tmp;
        updateheight(y);
        updateheight(x);
        return x;
    }


    node* insert(node *root, string s, int r){ // normal BST insert, then rebalance while returning up
        if(root==nullptr){

            return new node(s,r);

        }

        if(r<root->roll){


            root->left=insert(root->left,s,r);


        }
        else if(r>root->roll){

            root->right=insert(root->right,s,r);

        }
        else{

            return root;

        } // duplicate case

        updateheight(root);
        int bf=getBalance(root); // bf outside -1..1 means this node is unbalanced

        if(bf>1 && r<root->left->roll){


            return rotateright(root);


        } // LL
        if(bf>1 && r>root->left->roll){ // LR
            root->left=rotateleft(root->left);
            return rotateright(root);
        }
        if(bf<-1 && r>root->right->roll){

            return rotateleft(root);

        } // RR
        if(bf<-1 && r<root->right->roll){ // RL
            root->right=rotateright(root->right);
            return rotateleft(root);
        }
        return root;
    }


    bool search(node *root,int r){
        if(root==nullptr){

            return false;

        }
        if(r==root->roll){

            return true;

        }
        if(r<root->roll){

            return search(root->left,r);

        }
        return search(root->right,r);
    }


    int searchcount(node *root,int r){ // same as search but returns number of nodes visited
        int count=0;
        while(root!=nullptr){
            count++;
            if(r==root->roll){

                return count;

                
       
            }
            if(r<root->roll) root=root->left;
            else root=root->right;
        }
        return count;
    }


    void inorder(node *root){ // left, node, right: prints in sorted roll order
       
        if(root==nullptr) return;
       
       
        inorder(root->left);
        cout<<"Roll Number: "<<root->roll<<" : Name: "<<root->name<<endl;
        inorder(root->right);
    }


    void preorder(node *root){
        if(root==nullptr) return;
       
        cout<<"Roll: "<<root->roll<<" Name: "<<root->name<<endl;
       
       
        preorder(root->left);
        preorder(root->right);
    }


    void levelorder(node *root){
       
        if(root==nullptr) return;
       
        queue<node*> q; // queue gives level by level (breadth first) order
        q.push(root);
        while(!q.empty()){
       
            node *current=q.front();
            q.pop();
       
            cout<<current->roll<<" ";
       
            if(current->left!=nullptr) q.push(current->left);
       
            if(current->right!=nullptr) q.push(current->right);
        }
        cout<<endl;
    }


    node *inordersuccess(node *root){ // smallest node of a subtree
        while(root->left!=nullptr) root=root->left;
        return root;
    }


    node *deletion(node *root,int r){ // delete by roll number, then rebalance
        if(root==nullptr){

            return nullptr;

        }

        if(r<root->roll){


            root->left=deletion(root->left,r);


        }
        else if(r>root->roll){

            root->right=deletion(root->right,r);

        }
        else{
            if(root->left==nullptr && root->right==nullptr){
                delete root;
                root=nullptr;
            }
            else if(root->left!=nullptr && root->right==nullptr){
                node *tmp=root;
                root=root->left;
                delete tmp;
            }
            else if(root->left==nullptr && root->right!=nullptr){
                node *tmp=root;
                root=root->right;
                delete tmp;
            }
            else{
                node *inord=inordersuccess(root->right); // two children: copy the successor here, then delete it from the right side
                root->roll=inord->roll;
                root->name=inord->name;
                root->right=deletion(root->right,inord->roll);
            }
        }

        if(root==nullptr){


            return root;


        }

        updateheight(root);
        int bf=getBalance(root);

        if(bf>1 && getBalance(root->left)>=0){ // after delete, the child's balance decides single or double rotation


            return rotateright(root);


        } // LL
        if(bf>1 && getBalance(root->left)<0){ // LR
            root->left=rotateleft(root->left);
            return rotateright(root);
        }
        if(bf<-1 && getBalance(root->right)<=0){

            return rotateleft(root);

        } // RR
        if(bf<-1 && getBalance(root->right)>0){ // RL
            root->right=rotateright(root->right);
            return rotateleft(root);
        }
        return root;
    }
};

class bstnode{ // plain BST node, no height
public:
    int data;
    bstnode *left;
    bstnode *right;

    bstnode(int val){
        data=val;
        left=nullptr;
        right=nullptr;
    }
};

class BST{ // no rotations, never rebalances

    public:

    bstnode *insert(bstnode *root,int val){
        if(root==nullptr){

            return new bstnode(val);

        }
        if(val<root->data){

            root->left=insert(root->left,val);

        }
        else if(val>root->data){

            root->right=insert(root->right,val);

        }
        return root;
    }


    int searchcount(bstnode *root,int val){
        int count=0;
        while(root!=nullptr){
            count++;
            if(val==root->data){

                return count;

            }
            if(val<root->data) root=root->left;
            else root=root->right;
        }
        return count;
    }
};

int main(){
    AVL a1;

    // Task A: student records
    node *root=nullptr;
    string s[12]={"a","b","c","d","e","f","g","h","i","j","k","l"};
    int roll[12]={1,2,3,4,5,6,7,8,9,10,11,12};

    for(int i=0;i<12;i++){


        root=a1.insert(root,s[i],roll[i]);


    }

    cout<<"========== TASK A: STUDENT RECORDS =========="<<endl;
    cout<<"Root: "<<root->roll<<endl;
    cout<<"Tree Height: "<<root->height<<endl;
    cout<<"Preorder Traversal:"<<endl;
    a1.preorder(root);
    cout<<"Inorder Traversal:"<<endl;
    a1.inorder(root);

    root=a1.deletion(root,12);
    cout<<"After deleting roll number 12:"<<endl;
    a1.inorder(root);
    cout<<"Search 1: "<<(a1.search(root,1)?"Found":"Not Found")<<endl;
    cout<<"Search 12: "<<(a1.search(root,12)?"Found":"Not Found")<<endl;



    // Task B: compare the number of nodes visited
    node *avlroot=nullptr;
    bstnode *bstroot=nullptr;
    BST b1;

    for(int i=1;i<=1000;i++){ // sorted inserts into both trees
        avlroot=a1.insert(avlroot,to_string(i),i);
        bstroot=b1.insert(bstroot,i);
    }

    cout<<"\n========== TASK B: AVL VS BST =========="<<endl;
    cout<<"Values inserted: 1000 (1 to 1000, sorted)"<<endl;
    cout<<"Value searched: 1000"<<endl;
    cout<<"AVL nodes visited: "<<a1.searchcount(avlroot,1000)<<endl;
    cout<<"BST nodes visited: "<<b1.searchcount(bstroot,1000)<<endl;



    // Task C: level order traversal example
    node *levelroot=nullptr;
    int values[6]={10,20,30,40,50,25};
    for(int i=0;i<6;i++){

        levelroot=a1.insert(levelroot,to_string(values[i]),values[i]);

    }

    cout<<"\n========== TASK C: LEVEL ORDER =========="<<endl;
    cout<<"Level order: ";
    a1.levelorder(levelroot);

    return 0;
}