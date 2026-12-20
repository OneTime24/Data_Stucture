


class Queue {
private:
    int* arr;
    int* front;
    int* rear;
    int* end;   // points to the last slot of the array

public:
    Queue(int size) {
        arr = new int[size];
        front = nullptr;
        rear = nullptr;
        end = arr + size - 1;
    }

    void Enqueue(int val) {
        // Overflow check
        if (rear == end) {
            cout << "Queue Overflow" << endl;
            return;
        }

        if (front == nullptr) {
            front = arr;
            rear = arr;
        } else {
            rear++;
        }

        *rear = val;
    }

    int Dequeue() {
        // Underflow check
        if (front == nullptr || front > rear) {
            cout << "Queue Underflow" << endl;
            return -1;
        }

        int val = *front;
        front++;

        // Reset when the queue becomes empty
        if (front > rear) {
            front = nullptr;
            rear = nullptr;
        }

        return val;
    }
};