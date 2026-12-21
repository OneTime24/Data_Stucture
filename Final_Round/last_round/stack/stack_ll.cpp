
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


class stack{

    private:

    node *top;


    public:

    stack(){
        top=nullptr;
    }


    void push(int val){

        node *newnode=new node(val);

        newnode->next=top;

        top=newnode;
    }


    void pop(){

        if(top==nullptr){
            cout<<"Stack Underflow"<<endl;
            return;
        }

        node *temp=top;

        top=top->next;

        delete temp;
    }


    int peek(){

        if(top==nullptr){
            return -1;
        }

        return top->data;
    }


    bool isEmpty(){

        return top==nullptr;
    }


    int count(){

        int c=0;

        node *temp=top;

        while(temp!=nullptr){

            c++;

            temp=temp->next;
        }

        return c;
    }


    void display(){

        node *temp=top;

        while(temp!=nullptr){

            cout<<temp->data<<" ";

            temp=temp->next;
        }

        cout<<endl;
    }


    ~stack(){

        while(top!=nullptr){

            node *temp=top;

            top=top->next;

            delete temp;
        }
    }

};


int main(){

    stack s1;

    s1.push(10);
    s1.push(20);
    s1.push(30);

    cout<<"Stack: ";
    s1.display();

    cout<<"Top: "<<s1.peek()<<endl;

    s1.pop();

    cout<<"After Pop: ";
    s1.display();

    cout<<"Count: "<<s1.count()<<endl;

    return 0;
}
