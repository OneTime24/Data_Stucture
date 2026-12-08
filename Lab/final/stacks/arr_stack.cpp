


#include <iostream>
using namespace std;



class stack{


    private:
    int *arr;
    int size;
    int top;


    public:

    stack(int s){
        size=s;
        arr=new int[size];

        top=-1;
    }


    bool isfull(){

        if(top==size-1){
            return true;
        }
        return false;
    }


    bool isempty(){
        return top==-1;
    }

    void push(int v){

        if(isfull()){
            cout<<"stack overflowed... "<<endl;
            return ;
        }
        top++;
        arr[top]=v;


    }   


    void pop(){
        if(isempty()){
            cout<<"stack underflowed..."<<endl;
            return ;
        }

        cout<<arr[top]<<endl;
        top--;
        
    }


    void display(){

        if(isempty()){
            cout<<"stack is empty////"<<endl;
            return ;
        }

        for(int i=top;i>=0;i--){

            cout<<arr[i]<<" ";

        }
    }
};


int main(){


    stack s1(10);
    s1.push(1);

    s1.push(2);
    s1.push(3);
    s1.push(4);
    s1.push(5);
    s1.push(6);

    s1.display();

    s1.pop();
    s1.pop();

    s1.display();


}