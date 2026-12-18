// Write functions
//  for: enqueue in Circular Queue & Deque; dequeue in Linear Queue & Priority Queue.

//a. Circular Queue — Complete Program
#include <iostream>
using namespace std;

class CircularQueue {

    int *arr;
    int size;
    int front;
    int rear;
    int noOfElements;

public:

    CircularQueue(int s) {

        size = s;
        arr = new int[size];

        front = -1;
        rear = -1;
        noOfElements = 0;
    }

    void enqueue(int val) {

        if(noOfElements == size) {
            cout << "Queue Overflow\n";
            return;
        }

        if(rear == size-1)
            rear = 0;
        else
            rear++;

        arr[rear] = val;

        if(front == -1)
            front = 0;

        noOfElements++;
    }

    int dequeue() {

        if(noOfElements == 0) {
            cout << "Queue Underflow\n";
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

    void display() {

        int i = front;

        for(int j=0; j<noOfElements; j++) {
            cout << arr[i] << " ";
            i = (i+1)%size;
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

}



//b. (b) Double-Ended Queue (Deque)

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

        int i = front;

        for(int j=0; j<noOfElements; j++) {
            cout << arr[i] << " ";
            i = (i+1)%size;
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

    cout << "Deleted Front: " << q.dequeueFront() << endl;
    cout << "Deleted Rear: " << q.dequeueRear() << endl;

    q.display();

}


//(c) Linear Queue

#include <iostream>
using namespace std;

class LinearQueue {

    int *arr;
    int size;
    int front;
    int rear;

public:

    LinearQueue(int s) {

        size = s;
        arr = new int[size];

        front = -1;
        rear = -1;
    }

    void enqueue(int val) {

        if(rear == size-1) {
            cout << "Queue Overflow\n";
            return;
        }

        if(front == -1)
            front = 0;

        rear++;

        arr[rear] = val;
    }

    int dequeue() {

        if(front == -1 || front > rear) {
            cout << "Queue Underflow\n";
            return -1;
        }

        int val = arr[front];

        front++;

        if(front > rear)
            front = rear = -1;

        return val;
    }

    void display() {

        if(front == -1) {
            cout << "Empty\n";
            return;
        }

        for(int i=front; i<=rear; i++) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }

    ~LinearQueue() {
        delete[] arr;
    }
};

int main() {

    LinearQueue q(5);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    q.display();

    cout << "Deleted: " << q.dequeue() << endl;
    cout << "Deleted: " << q.dequeue() << endl;

    q.display();

}

