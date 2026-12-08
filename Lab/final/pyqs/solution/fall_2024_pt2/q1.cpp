
#include <iostream>
#include <queue>
#include <string>
using namespace std;

class Parking {
public:
    struct Node {
        string id;
        Node *next;

        Node(string val) {
            id = val;
            next = nullptr;
        }
    };

    Node *head = nullptr;
    queue<string> waiting;
    int size;
    int count = 0;

    Parking(int s) {
        size = s;
    }

    void addVehicle(string id) {
        if (count < size) {
            Node *newNode = new Node(id);

            if (head == nullptr) {
                head = newNode;
            }
            else {
                Node *temp = head;

                while (temp->next != nullptr) {
                    temp = temp->next;
                }

                temp->next = newNode;
            }

            count++;
        }
        else {
            waiting.push(id);
        }

        display();
    }

    void removeVehicle(string id) {
        Node *temp = head;
        Node *prev = nullptr;

        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << id << " is not parked.\n";
            display();
            return;
        }

        if (prev == nullptr) {
            head = temp->next;
        }
        else {
            prev->next = temp->next;
        }

        delete temp;
        count--;

        // Let the first waiting vehicle enter
        if (!waiting.empty()) {
            string nextVehicle = waiting.front();
            waiting.pop();

            addVehicle(nextVehicle);
            return;
        }

        display();
    }

    void display() {
        cout << "Parking: [";

        Node *temp = head;

        while (temp != nullptr) {
            cout << temp->id;

            if (temp->next != nullptr)
                cout << ", ";

            temp = temp->next;
        }

        cout << "]";

        cout << ", Waiting Queue: [";

        queue<string> q = waiting;

        while (!q.empty()) {
            cout << q.front();
            q.pop();

            if (!q.empty())
                cout << ", ";
        }

        cout << "]\n\n";
    }
};

int main() {
    Parking p(3);

    p.addVehicle("Vehicle1");
    p.addVehicle("Vehicle2");
    p.addVehicle("Vehicle3");
    p.addVehicle("Vehicle4");

    p.removeVehicle("Vehicle2");

    p.addVehicle("Vehicle5");

    return 0;
}
