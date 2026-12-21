
#include <iostream>
using namespace std;

class stack{

    private:

    int arr[100];
    int top;


    public:

    stack(){
        top=-1;
    }


    void push(int val){

        if(top==99){
            cout<<"Stack Overflow"<<endl;
            return;
        }

        top++;

        arr[top]=val;
    }


    void pop(){

        if(top==-1){
            cout<<"Stack Underflow"<<endl;
            return;
        }

        top--;
    }


    int peek(){

        if(top==-1){
            return -1;
        }

        return arr[top];
    }


    bool isEmpty(){

        return top==-1;
    }


    bool isFull(){

        return top==99;
    }


    int count(){

        return top+1;
    }


    void display(){

        if(top==-1){
            cout<<"Empty Stack"<<endl;
            return;
        }

        for(int i=top; i>=0; i--){
            cout<<arr[i]<<" ";
        }

        cout<<endl;
    }

};


int main(){

    stack s1;

    s1.push(10);
    s1.push(20);
    s1.push(30);
    s1.push(40);

    cout<<"Original Stack: ";
    s1.display();

    cout<<"Top Element: "<<s1.peek()<<endl;

    s1.pop();

    cout<<"After Pop: ";
    s1.display();

    cout<<"Total Elements: "<<s1.count()<<endl;

    cout<<"Is Empty: "<<s1.isEmpty()<<endl;

    return 0;
}
