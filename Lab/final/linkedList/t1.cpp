
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class LinkedList {
public:
    Node* head;

    LinkedList() {
        head = nullptr;
    }

    void append(int val) {
        Node* newNode = new Node(val);

        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr) {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    void display() {
        Node* temp = head;

        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    bool search(int val) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->data == val) {
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    void insertAfter(int key, int val) {
        Node* temp = head;

        while (temp != nullptr && temp->data != key) {
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Value not found\n";
            return;
        }

        Node* newNode = new Node(val);

        newNode->next = temp->next;
        temp->next = newNode;
    }

    void remove(int val) {
        Node* temp = head;
        Node* prev = nullptr;

        while (temp != nullptr && temp->data != val) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Value not found\n";
            return;
        }

        if (prev == nullptr) {
            head = temp->next;
        }
        else {
            prev->next = temp->next;
        }

        delete temp;
    }
void reverse() {
    Node* prev = nullptr;
    Node* curr = head;
    Node* next = nullptr;

    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;

        prev = curr;
        curr = next;
    }

    head = prev;
}
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    ~LinkedList() {
        clear();
    }
};

int main() {
    LinkedList list;

    list.append(10);
    list.append(20);
    list.append(30);

    cout << "Linked List: ";
    list.display();

    cout << "Search 20: ";
    cout << (list.search(20) ? "Found" : "Not Found") << endl;

    list.insertAfter(20, 25);

    cout << "After insertion: ";
    list.display();

    list.remove(10);

    cout << "After deletion: ";
    list.display();

    list.reverse();

    cout << "After reverse: ";
    list.display();

    return 0;
}

