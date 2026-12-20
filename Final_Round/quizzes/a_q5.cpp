


#include <iostream>
using namespace std;

class Node{

    public:
    int data;
    Node *next;


    Node(int va){
        data=va;
        next=nullptr;
    }

};

class linkedl{


    public:

    Node *head=nullptr;

void sortedInsert(int val) {
    Node* newNode = new Node(val);

    // Empty list or insert before head
    if (head == nullptr || val <= head->data) {
        newNode->next = head;
        head = newNode;
        return;
    }

    Node* prev = nullptr;
    Node* curr = head;

    while (curr != nullptr && curr->data < val) {
        prev = curr;
        curr = curr->next;
    }

    prev->next = newNode;
    newNode->next = curr;
}

};

int main(){
    
}
