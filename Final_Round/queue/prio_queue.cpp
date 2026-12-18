#include <iostream>
using namespace std;

class PriorityQueue {

    int *arr;
    int *priority;
    int size;
    int capacity;

public:

    PriorityQueue(int s) {

        capacity = s;
        size = 0;

        arr = new int[capacity];
        priority = new int[capacity];
    }

    void enqueue(int val, int p) {

        if(size == capacity) {
            cout << "Overflow\n";
            return;
        }

        arr[size] = val;
        priority[size] = p;

        size++;
    }

    int dequeue() {

        if(size == 0) {
            cout << "Underflow\n";
            return -1;
        }

        int pos = 0;

        for(int i=1; i<size; i++) {

            if(priority[i] > priority[pos]) {
                pos = i;
            }
        }

        int val = arr[pos];

        for(int i=pos; i<size-1; i++) {

            arr[i] = arr[i+1];
            priority[i] = priority[i+1];
        }

        size--;

        return val;
    }

    void display() {

        for(int i=0; i<size; i++) {
            cout << arr[i] << "(" << priority[i] << ") ";
        }

        cout << endl;
    }

    ~PriorityQueue() {
        delete[] arr;
        delete[] priority;
    }
};

int main() {

    PriorityQueue q(5);

    q.enqueue(10, 2);
    q.enqueue(20, 5);
    q.enqueue(30, 1);
    q.enqueue(40, 4);

    q.display();

    cout << "Deleted: " << q.dequeue() << endl;

    q.display();

}