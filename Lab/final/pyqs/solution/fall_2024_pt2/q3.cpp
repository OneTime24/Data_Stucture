
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class Stack {
public:
    Node *top = nullptr;

    void push(int val) {
        Node *newNode = new Node(val);

        newNode->next = top;
        top = newNode;
    }

    void pop() {
        if (top == nullptr)
            return;

        Node *temp = top;
        cout << temp->data << " ";

        top = top->next;
        delete temp;
    }

    bool empty() {
        return top == nullptr;
    }
};

bool isPrime(int n) {
    if (n < 2)
        return false;

    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0)
            return false;
    }

    return true;
}

int main() {
    Stack s;

    for (int i = 2; i <= 100; i++) {
        if (isPrime(i)) {
            s.push(i);
        }
    }

    cout << "Prime numbers in descending order:\n";

    while (!s.empty()) {
        s.pop();
    }

    return 0;
}
