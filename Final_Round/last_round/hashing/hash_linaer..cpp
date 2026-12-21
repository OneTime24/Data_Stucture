#include <iostream>
using namespace std;

class HashTable {
    int table[10];
    int status[10]; // 0 = empty, 1 = occupied, 2 = deleted

public:
    HashTable() {
        for (int i = 0; i < 10; i++) {
            status[i] = 0;
        }
    }

    void insert(int key) {
        int index = key % 10;

        for (int i = 0; i < 10; i++) {
            int pos = (index + i) % 10;

            if (status[pos] == 0 || status[pos] == 2) {
                table[pos] = key;
                status[pos] = 1;
                return;
            }
        }

        cout << "Hash table full\n";
    }

    bool search(int key) {
        int index = key % 10;

        for (int i = 0; i < 10; i++) {
            int pos = (index + i) % 10;

            if (status[pos] == 0)
                return false;

            if (status[pos] == 1 && table[pos] == key)
                return true;
        }

        return false;
    }

    void remove(int key) {
        int index = key % 10;

        for (int i = 0; i < 10; i++) {
            int pos = (index + i) % 10;

            if (status[pos] == 0)
                return;

            if (status[pos] == 1 && table[pos] == key) {
                status[pos] = 2;
                return;
            }
        }
    }

    void display() {
        for (int i = 0; i < 10; i++) {
            cout << i << ": ";

            if (status[i] == 1)
                cout << table[i];
            else if (status[i] == 2)
                cout << "DELETED";
            else
                cout << "EMPTY";

            cout << endl;
        }
    }
};

int main() {
    HashTable h;

    h.insert(23);
    h.insert(43);
    h.insert(13);
    h.insert(27);
    h.insert(33);

    h.display();

    cout << h.search(13) << endl;

    h.remove(43);

    h.display();

    return 0;
}