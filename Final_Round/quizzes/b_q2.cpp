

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

void removeduplicates(){

    Node *curr = head;

    if(head == nullptr){
        cout << "Empty linked list...";
        return;
    }

    while(curr != nullptr){

        Node *tmp = curr->next;
        Node *prev = curr;

        while(tmp != nullptr){

            if(tmp->data == curr->data){

                prev->next = tmp->next;
                Node *rmn = tmp;
                tmp = tmp->next;
                delete rmn;

            }
            else{
                prev = tmp;
                tmp = tmp->next;
            }
        }

        curr = curr->next;
    }
}


};



int main(){

    LinkedList l1;
    l1.append(1);

     l1.append(2);
    l1.append(3);
    l1.append(4);
        l1.append(1);

            l1.append(1);


            l1.display();

            cout<<endl;


            l1.removeduplicates();


}