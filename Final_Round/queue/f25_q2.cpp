#include <iostream>
using namespace std;

class CircularQueue {

    int *arr;
    int size;
    int *front;
    int *rear;
    int count;

public:

    CircularQueue(int s) {

        size = s;
        arr = new int[size];

        front = arr;
        rear = arr-1;

        count = 0;
    }

    void enqueue(int val) {

        if(count == size) {
            cout << "Queue Overflow\n";
            return;
        }

        if(rear == arr+size-1)
            rear = arr;
        else
            rear++;

        *rear = val;
        count++;
    }

    int dequeue() {

        if(count == 0) {
            cout << "Queue Underflow\n";
            return -1;
        }

        int val = *front;

        if(front == arr+size-1)
            front = arr;
        else
            front++;

        count--;

        return val;
    }

    void display() {

        if(count == 0) {
            cout << "Queue is Empty\n";
            return;
        }

        int *p = front;

        for(int i=0; i<count; i++) {

            cout << *p << " ";

            if(p == arr+size-1)
                p = arr;
            else
                p++;
        }

        cout << endl;
    }

    ~CircularQueue() {
        delete[] arr;
    }
};

int main() {

    CircularQueue q(5);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    q.display();

    cout << "Deleted: " << q.dequeue() << endl;

    q.enqueue(50);
    q.enqueue(60);

    q.display();

    return 0;
}