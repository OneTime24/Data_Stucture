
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


class doublyCircular{

    private:

    node *head;


    public:

    doublyCircular(){
        head=nullptr;
    }


    void insertBegin(int val){

        node *newnode=new node(val);

        if(head==nullptr){

            head=newnode;

            newnode->next=head;
            newnode->prev=head;

            return;
        }

        node *last=head->prev;

        newnode->next=head;
        newnode->prev=last;

        last->next=newnode;

        head->prev=newnode;

        head=newnode;
    }


    void insertEnd(int val){

        node *newnode=new node(val);

        if(head==nullptr){

            head=newnode;

            newnode->next=head;
            newnode->prev=head;

            return;
        }

        node *last=head->prev;

        last->next=newnode;

        newnode->prev=last;

        newnode->next=head;

        head->prev=newnode;
    }


    void insertPos(int pos, int val){

        if(pos<0) return;

        if(pos==0){
            insertBegin(val);
            return;
        }

        if(head==nullptr) return;

        node *temp=head;

        int i=0;

        while(i<pos-1 && temp->next!=head){

            temp=temp->next;
            i++;
        }

        if(i!=pos-1){
            return;
        }

        node *newnode=new node(val);

        newnode->next=temp->next;

        newnode->prev=temp;

        temp->next->prev=newnode;

        temp->next=newnode;
    }


    void deleteBegin(){

        if(head==nullptr) return;

        if(head->next==head){

            delete head;
            head=nullptr;
            return;
        }

        node *temp=head;

        node *last=head->prev;

        head=head->next;

        head->prev=last;

        last->next=head;

        delete temp;
    }


    void deleteEnd(){

        if(head==nullptr) return;

        if(head->next==head){

            delete head;
            head=nullptr;
            return;
        }

        node *last=head->prev;

        node *newLast=last->prev;

        newLast->next=head;

        head->prev=newLast;

        delete last;
    }


    void deletePos(int pos){

        if(head==nullptr || pos<0) return;

        if(pos==0){
            deleteBegin();
            return;
        }

        node *temp=head;

        for(int i=0; i<pos && temp->next!=head; i++){
            temp=temp->next;
        }

        if(temp==head){
            return;
        }

        temp->prev->next=temp->next;

        temp->next->prev=temp->prev;

        delete temp;
    }


    bool search(int val){

        if(head==nullptr) return false;

        node *temp=head;

        do{

            if(temp->data==val){
                return true;
            }

            temp=temp->next;

        }while(temp!=head);

        return false;
    }


    int count(){

        if(head==nullptr) return 0;

        int c=0;

        node *temp=head;

        do{

            c++;

            temp=temp->next;

        }while(temp!=head);

        return c;
    }


    void reverse(){

        if(head==nullptr || head->next==head){
            return;
        }

        node *temp=head;

        do{

            node *nextNode=temp->next;

            swap(temp->next,temp->prev);

            temp=nextNode;

        }while(temp!=head);

        head=head->next;
    }


    void display(){

        if(head==nullptr){
            cout<<"Empty List"<<endl;
            return;
        }

        node *temp=head;

        do{

            cout<<temp->data<<" <-> ";

            temp=temp->next;

        }while(temp!=head);

        cout<<"Back to Head"<<endl;
    }


    void reverseDisplay(){

        if(head==nullptr) return;

        node *temp=head->prev;

        do{

            cout<<temp->data<<" <-> ";

            temp=temp->prev;

        }while(temp!=head->prev);

        cout<<"Back to Last"<<endl;
    }


    ~doublyCircular(){

        if(head==nullptr) return;

        node *last=head->prev;

        last->next=nullptr;

        while(head!=nullptr){

            node *temp=head;

            head=head->next;

            delete temp;
        }
    }

};


int main(){

    doublyCircular l1;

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


    cout<<"Total Nodes: "<<l1.count()<<endl;

    cout<<"Reverse Display: ";
    l1.reverseDisplay();


    l1.reverse();

    cout<<"After Reverse: ";
    l1.display();


    cout<<"Searching 30: ";

    if(l1.search(30)){
        cout<<"Found"<<endl;
    }else{
        cout<<"Not Found"<<endl;
    }

    return 0;
}
