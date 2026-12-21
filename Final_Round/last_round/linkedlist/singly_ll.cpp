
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


class linkedlist{

    private:

    node *head;


    public:

    linkedlist(){
        head=nullptr;
    }


    void insertBegin(int val){

        node *newnode=new node(val);

        newnode->next=head;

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
    }


    void insertPos(int pos, int val){

        if(pos<0){
            return;
        }

        if(pos==0){
            insertBegin(val);
            return;
        }

        node *temp=head;

        for(int i=0; i<pos-1 && temp!=nullptr; i++){
            temp=temp->next;
        }

        if(temp==nullptr){
            return;
        }

        node *newnode=new node(val);

        newnode->next=temp->next;

        temp->next=newnode;
    }


    void deleteBegin(){

        if(head==nullptr){
            return;
        }

        node *temp=head;

        head=head->next;

        delete temp;
    }


    void deleteEnd(){

        if(head==nullptr){
            return;
        }

        if(head->next==nullptr){

            delete head;
            head=nullptr;
            return;
        }

        node *temp=head;

        while(temp->next->next!=nullptr){
            temp=temp->next;
        }

        delete temp->next;

        temp->next=nullptr;
    }


    void deletePos(int pos){

        if(head==nullptr || pos<0){
            return;
        }

        if(pos==0){
            deleteBegin();
            return;
        }

        node *temp=head;

        for(int i=0; i<pos-1 && temp!=nullptr; i++){
            temp=temp->next;
        }

        if(temp==nullptr || temp->next==nullptr){
            return;
        }

        node *del=temp->next;

        temp->next=del->next;

        delete del;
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


    int count(){

        int c=0;

        node *temp=head;

        while(temp!=nullptr){

            c++;

            temp=temp->next;
        }

        return c;
    }


    void reverse(){

        node *prev=nullptr;
        node *curr=head;
        node *next=nullptr;

        while(curr!=nullptr){

            next=curr->next;

            curr->next=prev;

            prev=curr;

            curr=next;
        }

        head=prev;
    }


    int getMax(){

        if(head==nullptr){
            return -1;
        }

        int best=head->data;

        node *temp=head->next;

        while(temp!=nullptr){

            if(temp->data>best){
                best=temp->data;
            }

            temp=temp->next;
        }

        return best;
    }


    void destroy(){

        node *temp=head;

        while(temp!=nullptr){

            node *del=temp;

            temp=temp->next;

            delete del;
        }

        head=nullptr;
    }


    void display(){

        node *temp=head;

        while(temp!=nullptr){

            cout<<temp->data<<" -> ";

            temp=temp->next;
        }

        cout<<"NULL"<<endl;
    }


    ~linkedlist(){

        destroy();
    }

};


int main(){

    linkedlist l1;

    l1.insertBegin(20);
    l1.insertBegin(10);

    l1.insertEnd(40);
    l1.insertEnd(50);

    cout<<"Original List: ";
    l1.display();


    l1.insertPos(2,30);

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

    cout<<"Maximum: "<<l1.getMax()<<endl;


    cout<<"Searching 40: ";

    if(l1.search(40)){
        cout<<"Found"<<endl;
    }else{
        cout<<"Not Found"<<endl;
    }


    l1.reverse();

    cout<<"After Reverse: ";
    l1.display();


    return 0;
}
