// Q1. Swap Every Odd Node in a Doubly Circular 
// Linked List(Spring 2026 Final, Q4 — 20 marks, Mr. Samin Ahmed)  
//  Given a doubly circular linked list, swap every odd-positioned node pair:Input: 
//  786 -> 787 -> 788 -> 789 -> 790 -> 791 ->
//  792 -> back to 786Output: 788 -> 787 -> 786 -> 789 -> 792 -> 791 -> 790 -> back to 788


#include <iostream>
using namespace std;


class LinkedList{

    public:
    int data;
    LinkedList *next;
};

void swapOddNodes(LinkedList* Head, LinkedList* Tail) {

    if(Head == NULL || Head->next == Head)
        return;

    LinkedList* p = Head;

    while(p->next != Head && p->next->next != Head) {

        int temp = p->data;
        p->data = p->next->next->data;
        p->next->next->data = temp;

        p = p->next->next->next->next;

        if(p == Head)
            break;
    }
}


int main(){

}