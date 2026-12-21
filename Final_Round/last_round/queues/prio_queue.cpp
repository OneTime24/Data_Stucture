
#include <iostream>
using namespace std;

class PriorityQueue {
    int data[5];
    int priority[5];
    int rear;

public:
    PriorityQueue() {
        rear = -1;
    }

    bool isEmpty() {
        return rear == -1;
    }

    bool isFull() {
        return rear == 4;
    }

    void enqueue(int x, int p) {
        if (isFull()) {
            cout << "Queue is full\n";
            return;
        }

        rear++;

        data[rear] = x;
        priority[rear] = p;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }

        int highest = 0;

        for (int i = 1; i <= rear; i++) {
            if (priority[i] > priority[highest]) {
                highest = i;
            }
        }

        cout << "Removed: " << data[highest] << endl;

        for (int i = highest; i < rear; i++) {
            data[i] = data[i + 1];
            priority[i] = priority[i + 1];
        }

        rear--;
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }

        for (int i = 0; i <= rear; i++) {
            cout << data[i] << "(" << priority[i] << ") ";
        }

        cout << endl;
    }
};

int main() {
    PriorityQueue q;

    q.enqueue(10, 2);
    q.enqueue(20, 5);
    q.enqueue(30, 1);
    q.enqueue(40, 4);

    q.display();

    q.dequeue();

    q.display();

    return 0;
}
