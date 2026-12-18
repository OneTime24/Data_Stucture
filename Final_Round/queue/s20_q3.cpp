

#include <iostream>
using namespace std;

class Node {

public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class QueueUsingCLL {

    Node* tail;
    int count;
    int maxSize;

public:

    QueueUsingCLL(int cap) {

        tail = NULL;
        count = 0;
        maxSize = cap;
    }

    void enqueue(int val) {

        if(count == maxSize) {
            cout << "Overflow\n";
            return;
        }

        Node* n = new Node(val);

        if(tail == NULL) {

            tail = n;
            tail->next = tail;

        }
        else {

            n->next = tail->next;
            tail->next = n;
            tail = n;

        }

        count++;
    }

    int dequeue() {

        if(tail == NULL) {
            cout << "Underflow\n";
            return -1;
        }

        Node* front = tail->next;

        int val = front->data;

        if(front == tail) {

            delete front;
            tail = NULL;

        }
        else {

            tail->next = front->next;
            delete front;

        }

        count--;

        return val;
    }

    void display() {

        if(tail == NULL) {
            cout << "Queue is Empty\n";
            return;
        }

        Node* temp = tail->next;

        do {
            cout << temp->data << " ";
            temp = temp->next;
        }
        while(temp != tail->next);

        cout << endl;
    }

    ~QueueUsingCLL() {

        while(tail != NULL) {
            dequeue();
        }

    }
};

int main() {

    QueueUsingCLL q(5);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);

    q.display();

    cout << "Deleted: " << q.dequeue() << endl;

    q.enqueue(50);

    q.display();

    return 0;
}