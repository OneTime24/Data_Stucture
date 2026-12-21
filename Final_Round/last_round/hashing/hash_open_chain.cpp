#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class HashTable {
    Node* table[10];

public:
    HashTable() {
        for (int i = 0; i < 10; i++)
            table[i] = NULL;
    }

    void insert(int key) {
        int index = key % 10;

        Node* temp = new Node(key);

        if (table[index] == NULL) {
            table[index] = temp;
        }
        else {
            Node* curr = table[index];

            while (curr->next != NULL)
                curr = curr->next;

            curr->next = temp;
        }
    }

    bool search(int key) {
        int index = key % 10;

        Node* curr = table[index];

        while (curr != NULL) {
            if (curr->data == key)
                return true;

            curr = curr->next;
        }

        return false;
    }

    void remove(int key) {
        int index = key % 10;

        Node* curr = table[index];
        Node* prev = NULL;

        while (curr != NULL) {
            if (curr->data == key) {
                if (prev == NULL)
                    table[index] = curr->next;
                else
                    prev->next = curr->next;

                delete curr;
                return;
            }

            prev = curr;
            curr = curr->next;
        }
    }

    void display() {
        for (int i = 0; i < 10; i++) {
            cout << i << ": ";

            Node* curr = table[i];

            while (curr != NULL) {
                cout << curr->data << " -> ";
                curr = curr->next;
            }

            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable h;

    h.insert(23);
    h.insert(43);
    h.insert(13);
    h.insert(27);

    h.display();

    cout << "Search 43: " << h.search(43) << endl;

    h.remove(43);

    h.display();

    return 0;
}