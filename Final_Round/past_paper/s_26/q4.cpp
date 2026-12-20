
#include <iostream>
using namespace std;

// ================= NODE CLASS =================

class LinkedList {
public:
    int data;
    LinkedList* next;
    LinkedList* prev;

    LinkedList(int val) {
        data = val;
        next = nullptr;
        prev = nullptr;
    }
};

// ================= INSERT AT END =================

void insertAtEnd(LinkedList*& Head, LinkedList*& Tail, int val) {

    LinkedList* n = new LinkedList(val);

    if (Head == nullptr) {
        Head = n;
        Tail = n;

        Head->next = Head;
        Head->prev = Head;

        return;
    }

    n->prev = Tail;
    n->next = Head;

    Tail->next = n;
    Head->prev = n;

    Tail = n;
}

// ================= DISPLAY LIST =================

void display(LinkedList* Head) {

    if (Head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }

    LinkedList* curr = Head;

    do {
        cout << curr->data << " ";
        curr = curr->next;
    }
    while (curr != Head);

    cout << endl;
}

// ================= SWAP ODD NODES =================

void swapOddNoes(LinkedList* Head, LinkedList* Tail) {

    if (Head == nullptr || Head == Tail) {
        return;
    }

    LinkedList* curr = Head;

    while (curr != nullptr) {

        // Need at least 2 steps ahead without passing Tail
        if (curr == Tail || curr->next == Tail) {
            break;
        }

        LinkedList* first = curr;
        LinkedList* second = curr->next->next;

        int tmp = first->data;
        first->data = second->data;
        second->data = tmp;

        // Move to next odd-positioned node
        if (second == Tail || second->next == Tail) {
            break;
        }

        curr = second->next->next;
    }
}

// ================= MAIN =================

int main() {

    LinkedList* Head = nullptr;
    LinkedList* Tail = nullptr;

    // Insert nodes
    insertAtEnd(Head, Tail, 786);
    insertAtEnd(Head, Tail, 787);
    insertAtEnd(Head, Tail, 788);
    insertAtEnd(Head, Tail, 789);
    insertAtEnd(Head, Tail, 790);
    insertAtEnd(Head, Tail, 791);
    insertAtEnd(Head, Tail, 792);

    cout << "Original List: ";
    display(Head);

    // Swap consecutive odd-positioned nodes
    swapOddNoes(Head, Tail);

    cout << "After Swapping: ";
    display(Head);

    return 0;
}
