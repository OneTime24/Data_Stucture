




#include <iostream>
#include <string>
#include <algorithm>


using namespace std;

class node{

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


class AVL{

    public:


    int getHeight(node *root){
        if (root==nullptr){
            return 0;
        }

        return root->height;
    }

    int getBalance(node *root){
        if(root==nullptr){
            return 0;
        }

        return getHeight(root->left)-getHeight(root->right);
    }

    void updateheight(node *root){

        if(root==nullptr){
            return ;
        }

        int left=getHeight(root->left);
        int right=getHeight(root->right);

        root->height= 1 + max(left,right);
    }


    node *rotateleft(node *x){
    node *y=x->right;
    node *tmp=y->left;

    y->left=x;
    x->right=tmp;

    updateheight(x);
    updateheight(y);

    return y;
}


node *rotateright(node *y){
    node *x=y->left;
    node *tmp=x->right;

    x->right=y;
    y->left=tmp;

    updateheight(y);
    updateheight(x);

    return x;
}
    node* insert(node *root, string s, int r){
        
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
            return root;    //duolicate case
        }


        updateheight(root);

        int bf=getBalance(root);


        if(bf>1 && r<root->left->roll){     //RR
            return rotateright(root);
        }
        if(bf>1 && r>root->left->roll){     //LR
            root->left= rotateleft(root->left);
            return rotateright(root);
        }

        if(bf<-1 && r>root->right->roll){
            return rotateleft(root);
        }
        if(bf<-1 && r<root->right->roll){       //RL
            
            root->right=rotateright(root->right);
            return rotateleft(root);
        }   


        return root;
    }

    

    bool search(node *root, int r){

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


void inorder(node *root){

    if(root==nullptr){
        return ;
    }

    inorder(root->left);
    cout<<"Roll Number: "<< root->roll<<" : Name:  "<<root->name<<endl;

    inorder(root->right);
}



node *inordersuccess(node *root){

    while(root->left!=nullptr){
        root=root->left;
    }
    return root;
}

node *deletion(node *root, int r){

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
        }else if(root->left!=nullptr && root->right ==nullptr){
            node *tmp=root;
            root=root->left;
            delete tmp;
        }else if(root->left==nullptr && root->right !=nullptr){
            node *tmp=root;
            root=root->right;
            delete tmp;
        }else{

            node *inord=inordersuccess(root->right);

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


    if(bf>1 && getBalance(root->left)>=0){ //LL
        
        return rotateright(root);
        
    }

    if(bf>1 && getBalance(root->left)<0){   //LR
        root->left=rotateleft(root->left);
        return rotateright(root);
    }

    if(bf<-1 &&getBalance(root->right)<=0){      //RR
        return rotateleft(root);
    }

    if(bf<-1 && getBalance(root->right)>0){    //RL

        root->right=rotateright(root->right);
        return rotateleft(root);
    }


    return root;
}

    void preorder(node *root){

        if(root==nullptr){
            return;
        }

        cout<<"Roll: "<<root->roll<<" Name: "<<root->name<<endl;

        preorder(root->left);
        preorder(root->right);
    }

};




int main(){

    node *root=nullptr;

    AVL a1;

    string s[12]={"a","b","c","d","e","f","g","h","i","j","k","l"};

    int roll[12]={1,2,3,4,5,6,7,8,9,10,11,12};

    for(int i=0;i<12;i++){
        root=a1.insert(root,s[i],roll[i]);
    }

    cout<<"--- AFTER INSERTION ---\n";
    cout<<"\nRoot: "<<root->roll<<endl;
    cout<<"Tree Height: "<<root->height<<endl;

    cout<<"\nPreorder Traversal:\n";
    a1.preorder(root);
    cout<<"\nInorder Traversal:\n";
    a1.inorder(root);

    cout<<"\n--- DELETION ---\n";

    root=a1.deletion(root,12);

    a1.inorder(root);

    cout<<"\n--- SEARCH ---\n";

    cout << "Search 1: " << (a1.search(root,1) ? "Found" : "Not Found") << endl;
    cout << "Search 12: " << (a1.search(root,12) ? "Found" : "Not Found") << endl;
    return 0;
}