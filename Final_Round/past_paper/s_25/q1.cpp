
#include <iostream>
using namespace std;

class node {
public:
    int data;
    node* next;

    node(int v) {
        data = v;
        next = nullptr;
    }
};

class hashtable {
private:
    node** table;
    int size;

public:
    hashtable(int sz) {
        size = sz;
        table = new node*[size];
        for (int i = 0; i < size; i++) {
            table[i] = nullptr;
        }
    }

    int hashfunc(int key) {
        return key % size;
    }

    void insert(int key) {
        int h = hashfunc(key);
        node* n = new node(key);

        if (table[h] == nullptr) {
            table[h] = n;
        } else {
            node* tmp = table[h];
            while (tmp->next != nullptr) {
                tmp = tmp->next;
            }
            tmp->next = n;
        }
    }

    void search(int key) {
        int h = hashfunc(key);
        node* tmp = table[h];

        while (tmp != nullptr) {
            if (tmp->data == key) {
                cout << "Found: " << tmp->data << endl;
                return;
            }
            tmp = tmp->next;
        }

        cout << "Not Found" << endl;
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << i << ": ";
            node* tmp = table[i];
            while (tmp != nullptr) {
                cout << tmp->data << " -> ";
                tmp = tmp->next;
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    hashtable t1(10);
    t1.insert(10);
    t1.insert(20);
    t1.insert(25);
    t1.insert(7);
    t1.insert(30);

    t1.display();
    t1.search(20);
    t1.search(99);
}