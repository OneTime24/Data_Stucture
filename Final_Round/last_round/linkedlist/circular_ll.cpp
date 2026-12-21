
#include <iostream>
using namespace std;

class node{

    public:

    int data;
    node *next;

    node(int val){
        data=val;
        next=nullptr;
    }
};


class circularList{

    private:

    node *head;


    public:

    circularList(){
        head=nullptr;
    }


    void insertBegin(int val){

        node *newnode=new node(val);

        if(head==nullptr){

            head=newnode;
            newnode->next=head;
            return;
        }

        node *temp=head;

        while(temp->next!=head){
            temp=temp->next;
        }

        newnode->next=head;

        temp->next=newnode;

        head=newnode;
    }


    void insertEnd(int val){

        node *newnode=new node(val);

        if(head==nullptr){

            head=newnode;
            newnode->next=head;
            return;
        }

        node *temp=head;

        while(temp->next!=head){
            temp=temp->next;
        }

        temp->next=newnode;

        newnode->next=head;
    }


    void insertPos(int pos, int val){

        if(pos<0) return;

        if(pos==0){
            insertBegin(val);
            return;
        }

        node *temp=head;

        if(temp==nullptr) return;

        for(int i=0; i<pos-1 && temp->next!=head; i++){
            temp=temp->next;
        }

        if(temp->next==head && pos>0){
            // End insertion is valid here
        }

        node *newnode=new node(val);

        newnode->next=temp->next;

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

        node *last=head;

        while(last->next!=head){
            last=last->next;
        }

        head=head->next;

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

        node *temp=head;

        while(temp->next->next!=head){
            temp=temp->next;
        }

        node *del=temp->next;

        temp->next=head;

        delete del;
    }


    void deletePos(int pos){

        if(head==nullptr || pos<0) return;

        if(pos==0){
            deleteBegin();
            return;
        }

        node *temp=head;

        for(int i=0; i<pos-1 && temp->next!=head; i++){
            temp=temp->next;
        }

        if(temp->next==head){
            return;
        }

        node *del=temp->next;

        temp->next=del->next;

        delete del;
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

        node *prev=nullptr;
        node *curr=head;
        node *next=nullptr;

        do{

            next=curr->next;

            curr->next=prev;

            prev=curr;

            curr=next;

        }while(curr!=head);

        head->next=prev;

        head=prev;
    }


    void display(){

        if(head==nullptr){
            cout<<"Empty List"<<endl;
            return;
        }

        node *temp=head;

        do{

            cout<<temp->data<<" -> ";

            temp=temp->next;

        }while(temp!=head);

        cout<<"Back to Head"<<endl;
    }


    ~circularList(){

        if(head==nullptr) return;

        node *last=head;

        while(last->next!=head){
            last=last->next;
        }

        last->next=nullptr;

        while(head!=nullptr){

            node *temp=head;

            head=head->next;

            delete temp;
        }
    }

};


int main(){

    circularList l1;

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

    cout<<"Searching 30: ";

    if(l1.search(30)){
        cout<<"Found"<<endl;
    }else{
        cout<<"Not Found"<<endl;
    }


    l1.reverse();

    cout<<"After Reverse: ";
    l1.display();

    return 0;
}
