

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


node *front=nullptr;
node *rear=nullptr;




class queue{

    private:

    int cnt;


    public:
    queue(){
        cnt=0;
    }



    bool isempty(){
        if(rear==nullptr){
            return true;
        }
        return false;
    }
    void enqueue(int v){

            node *tmp=new node(v);
            if(front==nullptr){

                front=rear=tmp;
                cnt++;
                return ;
            }

            rear->next=tmp;
            rear=tmp;
            cnt++;
        
        
    }

    void dequeue(){

        if(!isempty()){

            cout<<front->data<<" deuqueed... "<<endl;

            front=front->next;
            cnt--;
        }
        else{
            cout<<"QUEUE UNDERFLOWD...."<<endl;
        }
    }

    void traverse(){

        if(isempty()){
            cout<<"QUEUE EMPTY>..."<<endl;
            return ;
        }

        node *tmp=front;

        while(tmp!=nullptr){

            cout<<tmp->data<<" ";
            tmp=tmp->next;
        }


    }  


};


int main(){


    queue q1;


    q1.enqueue(1);
    q1.enqueue(2);
    q1.enqueue(3);
    q1.enqueue(4);
    q1.enqueue(5);

    q1.traverse();

    q1.dequeue();

    q1.dequeue();
    q1.traverse();
}