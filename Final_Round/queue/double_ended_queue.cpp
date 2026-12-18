#include <iostream>
using namespace std;

class Deque {

    int *arr;
    int size;
    int front;
    int rear;
    int noOfElements;

public:

    Deque(int s) {
        size = s;
        arr = new int[size];

        front = -1;
        rear = -1;
        noOfElements = 0;
    }

    void enqueueFront(int val) {

        if(noOfElements == size) {
            cout << "Overflow\n";
            return;
        }

        if(front == -1) {
            front = rear = 0;
        }
        else if(front == 0) {
            front = size-1;
        }
        else {
            front--;
        }

        arr[front] = val;
        noOfElements++;
    }

    void enqueueRear(int val) {

        if(noOfElements == size) {
            cout << "Overflow\n";
            return;
        }

        if(rear == -1) {
            front = rear = 0;
        }
        else if(rear == size-1) {
            rear = 0;
        }
        else {
            rear++;
        }

        arr[rear] = val;
        noOfElements++;
    }

    int dequeueFront() {

        if(noOfElements == 0) {
            cout << "Underflow\n";
            return -1;
        }

        int val = arr[front];

        if(front == rear) {
            front = rear = -1;
        }
        else if(front == size-1) {
            front = 0;
        }
        else {
            front++;
        }

        noOfElements--;

        return val;
    }

    int dequeueRear() {

        if(noOfElements == 0) {
            cout << "Underflow\n";
            return -1;
        }

        int val = arr[rear];

        if(front == rear) {
            front = rear = -1;
        }
        else if(rear == 0) {
            rear = size-1;
        }
        else {
            rear--;
        }

        noOfElements--;

        return val;
    }

    void display() {

        if(noOfElements == 0) {
            cout << "Empty\n";
            return;
        }

        int i = front;

        for(int j=0; j<noOfElements; j++) {

            cout << arr[i] << " ";

            i = (i+1) % size;
        }

        cout << endl;
    }

    ~Deque() {
        delete[] arr;
    }
};

int main() {

    Deque q(5);

    q.enqueueRear(10);
    q.enqueueRear(20);
    q.enqueueRear(30);

    q.enqueueFront(5);
    q.enqueueFront(2);

    q.display();

    cout << q.dequeueFront() << endl;
    cout << q.dequeueRear() << endl;

    q.display();

}