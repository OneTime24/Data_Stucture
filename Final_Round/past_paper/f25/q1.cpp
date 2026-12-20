


#include <iostream>
using namespace std;



class node{

    public:
    int data;
    node *next;

    node(int v){
        data=v;
        next=nullptr;
    }
};


int joseph(int n, int k){

    node *head=new node(1);

    node *curr=head;
    for(int i=2;i<=n;i++){

        curr->next=new node(i);
        curr=curr->next;
    }

    curr->next=head;
    curr=head;


    while(curr->next!=curr){

        for(int i=1;i<k-1;i++){
            curr=curr->next;


        }

        node *tmp=curr->next;
        curr->next=tmp->next;

        delete tmp;

        curr=curr->next;
    }


    return curr->data;
}
int main(){



    cout<<joseph(10,2);

}