


//implementaing queue using array



#include <iostream>
// #include <queue>
using namespace std;



class queue{

    private:

    int *arr;
    int size;

    int front;
    int rear;


    int cnt;


    public:

    queue(int sz){

        front=-1;
        rear=-1;
        cnt=0;

        arr=new int[sz];
        size=sz;
    }




    bool isfull(){
    return cnt==size;
}

bool isempty(){
    return cnt==0;
}


void enqueue(int v){

    if(isfull()){
        cout<<"QUEUE OVERFLOW"<<endl;
        return;
    }

    arr[rear]=v;
    rear=(rear+1)%size;

    cnt++;
}


void dequeue(){

    if(isempty()){
        cout<<"QUEUE UNDERFLOW"<<endl;
        return;
    }

    cout<<arr[front]<<" Dequeued..."<<endl;

    front=(front+1)%size;

    cnt--;
}


void traverse(){

    if(isempty()){
        cout<<"Empty queue"<<endl;
        return;
    }

    int i=front;

    for(int j=0;j<cnt;j++){

        cout<<arr[i]<<" ";

        i=(i+1)%size;
    }

    cout<<endl;
}


    ~queue(){
        delete[] arr;
    }

};


int main(){



    queue q1(5);

    q1.enqueue(1);
    q1.enqueue(2);

    q1.enqueue(3);
    q1.enqueue(4);

    q1.enqueue(5);
    // q1.enqueue(6);

    // q1.enqueue(7);
    // q1.enqueue(8);

    q1.traverse();

}