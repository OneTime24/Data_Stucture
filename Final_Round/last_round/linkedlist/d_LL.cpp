
#include <iostream>
using namespace std;

class node{

    public:

    int data;
    node *prev;
    node *next;

    node(int val){
        data=val;
        prev=nullptr;
        next=nullptr;
    }
};


class doublyList{

    private:

    node *head;

    public:

    doublyList(){
        head=nullptr;
    }


    void insertBegin(int val){

        node *newnode=new node(val);

        if(head==nullptr){
            head=newnode;
            return;
        }

        newnode->next=head;

        head->prev=newnode;

        head=newnode;
    }


    void insertEnd(int val){

        node *newnode=new node(val);

        if(head==nullptr){
            head=newnode;
            return;
        }

        node *temp=head;

        while(temp->next!=nullptr){
            temp=temp->next;
        }

        temp->next=newnode;

        newnode->prev=temp;
    }


    void insertPos(int pos, int val){

        if(pos<0) return;

        if(pos==0){
            insertBegin(val);
            return;
        }

        node *temp=head;

        for(int i=0; i<pos-1 && temp!=nullptr; i++){
            temp=temp->next;
        }

        if(temp==nullptr) return;

        node *newnode=new node(val);

        newnode->next=temp->next;
        newnode->prev=temp;

        if(temp->next!=nullptr){
            temp->next->prev=newnode;
        }

        temp->next=newnode;
    }


    void deleteBegin(){

        if(head==nullptr) return;

        node *temp=head;

        head=head->next;

        if(head!=nullptr){
            head->prev=nullptr;
        }

        delete temp;
    }


    void deleteEnd(){

        if(head==nullptr) return;

        if(head->next==nullptr){
            delete head;
            head=nullptr;
            return;
        }

        node *temp=head;

        while(temp->next!=nullptr){
            temp=temp->next;
        }

        temp->prev->next=nullptr;

        delete temp;
    }


    void deletePos(int pos){

        if(head==nullptr || pos<0) return;

        if(pos==0){
            deleteBegin();
            return;
        }

        node *temp=head;

        for(int i=0; i<pos && temp!=nullptr; i++){
            temp=temp->next;
        }

        if(temp==nullptr) return;

        temp->prev->next=temp->next;

        if(temp->next!=nullptr){
            temp->next->prev=temp->prev;
        }

        delete temp;
    }


    bool search(int val){

        node *temp=head;

        while(temp!=nullptr){

            if(temp->data==val){
                return true;
            }

            temp=temp->next;
        }

        return false;
    }


    void reverse(){

        node *temp=head;
        node *swapPtr=nullptr;

        while(temp!=nullptr){

            swapPtr=temp->prev;

            temp->prev=temp->next;

            temp->next=swapPtr;

            temp=temp->prev;
        }

        if(swapPtr!=nullptr){
            head=swapPtr->prev;
        }
    }


    void display(){

        node *temp=head;

        while(temp!=nullptr){

            cout<<temp->data<<" <-> ";

            temp=temp->next;
        }

        cout<<"NULL"<<endl;
    }


    void reverseDisplay(){

        if(head==nullptr) return;

        node *temp=head;

        while(temp->next!=nullptr){
            temp=temp->next;
        }

        while(temp!=nullptr){

            cout<<temp->data<<" <-> ";

            temp=temp->prev;
        }

        cout<<"NULL"<<endl;
    }


    ~doublyList(){

        while(head!=nullptr){

            node *temp=head;

            head=head->next;

            delete temp;
        }
    }

};


int main(){

    doublyList l1;

    l1.insertBegin(20);
    l1.insertBegin(10);

    l1.insertEnd(30);
    l1.insertEnd(40);

    cout<<"Original: ";
    l1.display();

    l1.insertPos(2,25);

    cout<<"After Insertion: ";
    l1.display();

    l1.deleteBegin();

    cout<<"After Beginning Deletion: ";
    l1.display();

    l1.deleteEnd();

    cout<<"After End Deletion: ";
    l1.display();

    l1.deletePos(1);

    cout<<"After Position Deletion: ";
    l1.display();

    cout<<"Reverse Display: ";
    l1.reverseDisplay();

    l1.reverse();

    cout<<"After Reverse: ";
    l1.display();

    return 0;
}
