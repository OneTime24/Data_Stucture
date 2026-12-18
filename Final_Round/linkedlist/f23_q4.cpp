
// Write a recursive function to print all values in a Circular Linked List.   

#include <iostream>
using namespace std;


class node{

    public:
    int data;
    node *next;
};

void printcall(node *head,node *curr){

    if(head==nullptr) return ;

    cout<<curr->data<<" ";

    if(curr->next==head){
        return ;
    }
    printcall(head,curr->next);


}

int main(){


}