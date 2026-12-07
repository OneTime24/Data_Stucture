

#include <iostream>

using namespace std;






class AVL{

    private:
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

    public:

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
            return rightRotate(root->left); 
        }


        if(bf<-1 && key>root->right->data){         //RR
            return rightRotate(root->right);
        }


        if(bf>1 && key>root->left->data){           //LR
            root->left=leftRotate(root->left);
            return rightRotate(root);
        }

        
        if(bf<-1 && key<root->left->data){          //RL
            root->right=rightRotate(root->right);
            return leftRotate(root);
        }


        return root;

    }

    node *minvalNode(node *root){           //inorder successor

        if(root==nullptr){
            return nullptr;
        }

        while(root!=nullptr){

            root=root->left;
        }
        return root;
    }



    node *deleteNode(node *root, int key){

        if(root==nullptr){
            return nullptr;
        }

        if(key<root->data){
            root->left=deleteNode(root->left,key);
        }

        else if(key>root->data){
            root->right=deleteNode(root->right,key);
        } else{

            // np child

            if(root->left==nullptr && root->right==nullptr){
                delete root;
                root=nullptr;
            }

            //one child:
            node *tmp=nullptr;
            if(root->left==nullptr){
                tmp=root->right;
            root=tmp;
            delete tmp;

            }else{

                tmp=root->left;
                root=tmp;
              delete tmp;

            }


            node *inorder=minvalNode(root->right);


            root->data=inorder->data;

            root->right=deleteNode(root->right,root->data);



            if (root==nullptr){
                return root;
            }
            
            updateHeight(root);


            int bf=getBalance(root);


            if(bf>1 && getBalance(root->left)>=0){

                return leftRotate(root);
            }
            
            if(bf>1 && getBalance(root->left)<0){       //lr
                root->left=leftRotate(root->left);
                return rightRotate(root->right);
            }

            if(bf<-1 && getBalance(root->right)<=0){    //RR
                return leftRotate(root);
            }
            if(bf<-1 && getBalance(root->right)>0){         //RL

                root->right=rightRotate(root->right);

                return leftRotate(root);

            }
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
            cout<<"EMPTY TREE....\n";
        }

        inorder(root->left);
        cout<<root->data<<" ";

        inorder(root->right);
    }
};


int main(){

    AVL t1;


    int arr[]={1,2,3,4,5};

    for(int i:arr){

        root=t1.insert(root,arr[i]);

    }



}