
#include <iostream>
#include <stack>
using namespace std;

class queue{


    private:

    stack<int> s1;
    
    stack<int> s2;

    public:

    void enqueue(int val){

        s1.push(val);
    }

    void dequeue(){


        if(s1.empty() && s2.empty()){
        
            cout<<"QUEUE EMPTY"<<endl;
            return;
        }


        if(s2.empty()){


            while(!s1.empty()){
            
                s2.push(s1.top());
                s1.pop();
            }
        }

        cout<<s2.top()<<" dequeued"<<endl;
        s2.pop();
    }

    int front(){

        if(s1.empty() && s2.empty()){
            cout<<"QUEUE EMPTY"<<endl;
            return -1;
        }

        if(s2.empty()){

            while(!s1.empty()){
                s2.push(s1.top());
                s1.pop();
            }
        }



        return s2.top();
    }

    bool isempty(){

        return s1.empty() && s2.empty();
    }

};

int main(){

    queue q1;

    q1.enqueue(10);
    
    q1.enqueue(20);
    q1.enqueue(30);
    
    
    q1.enqueue(40);

    cout<<"Front: "<<q1.front()<<endl;

    
    q1.dequeue();
    q1.dequeue();

    
    q1.enqueue(50);
    
    q1.enqueue(60);

    cout<<"Front: "<<q1.front()<<endl;

    q1.dequeue();
    q1.dequeue();
    q1.dequeue();
    
    
    q1.dequeue();

    return 0;
}
