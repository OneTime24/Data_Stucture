// vQ3. Recursive Count & Recursive Delete in Linked Lists

#include <iostream>
using namespace std;


class node{
    public:

    int info;
    node *next;
};


int countDLL(node* curr) {
    if (curr == nullptr) return 0;
    return 1 + countDLL(curr->next);
}

void deleteNode(node* &curr, int val) {
    if (curr == nullptr) return;

    if (curr->data == val) {
        node* temp = curr;
        curr = curr->next; // bypasses temp in parent's pointer
        delete temp;
        return;
    }
    deleteNode(curr->next, val);
}