
#include <iostream>
#include <string>
#include <stack>
using namespace std;


struct node {

    char data;
    node *next;

    node(char ch) {
        data = ch;
        next = nullptr;
    }
};


struct operation {

    char ch;
    int pos;
    string type;
};


class editor {

    node *head = nullptr;

    stack<operation> undo;
    stack<operation> redo;


public:


    // Insert character into linked list.
    void insert(int pos, char ch) {

        if(pos < 0) {
            return;
        }

        node *tmp = new node(ch);

        if(pos == 0) {
            tmp->next = head;
            head = tmp;
            return;
        }

        node *curr = head;

        for(int i=0; i<pos-1 && curr!=nullptr; i++) {
            curr = curr->next;
        }

        if(curr == nullptr) {
            delete tmp;
            return;
        }

        tmp->next = curr->next;
        curr->next = tmp;
    }


    // Delete character and return its value.
    char remove(int pos) {

        if(head == nullptr || pos < 0) {
            return '\0';
        }

        node *tmp;

        if(pos == 0) {
            tmp = head;
            head = head->next;
        }
        else {

            node *curr = head;

            for(int i=0; i<pos-1 && curr!=nullptr; i++) {
                curr = curr->next;
            }

            if(curr == nullptr || curr->next == nullptr) {
                return '\0';
            }

            tmp = curr->next;
            curr->next = tmp->next;
        }

        char ch = tmp->data;

        delete tmp;

        return ch;
    }


    // Normal insertion.
    void insert_char(int pos, char ch) {

        insert(pos, ch);

        undo.push({ch, pos, "insert"});

        // New operation invalidates redo history.
        while(!redo.empty()) {
            redo.pop();
        }
    }


    // Normal deletion.
    void delete_char(int pos) {

        char ch = remove(pos);

        if(ch == '\0') {
            cout << "Invalid position!" << endl;
            return;
        }

        undo.push({ch, pos, "delete"});

        while(!redo.empty()) {
            redo.pop();
        }
    }


    // Undo most recent operation.
    void undo_action() {

        if(undo.empty()) {
            cout << "Nothing to undo!" << endl;
            return;
        }

        operation op = undo.top();
        undo.pop();

        if(op.type == "insert") {
            remove(op.pos);
        }
        else {
            insert(op.pos, op.ch);
        }

        redo.push(op);
    }


    // Redo most recently undone operation.
    void redo_action() {

        if(redo.empty()) {
            cout << "Nothing to redo!" << endl;
            return;
        }

        operation op = redo.top();
        redo.pop();

        if(op.type == "insert") {
            insert(op.pos, op.ch);
        }
        else {
            remove(op.pos);
        }

        undo.push(op);
    }


    // Display current text.
    void display() {

        node *curr = head;

        while(curr != nullptr) {
            cout << curr->data;
            curr = curr->next;
        }

        cout << endl;
    }


    // Free linked list memory.
    ~editor() {

        while(head != nullptr) {
            node *tmp = head;
            head = head->next;
            delete tmp;
        }
    }

};


int main() {

    editor e;

    e.insert_char(0, 'c');
    e.insert_char(1, 'a');
    e.insert_char(2, 't');

    cout << "Text: ";
    e.display();


    e.insert_char(2, 'r');

    cout << "After insertion: ";
    e.display();


    e.delete_char(1);

    cout << "After deletion: ";
    e.display();


    e.undo_action();

    cout << "After undo: ";
    e.display();


    e.undo_action();

    cout << "After second undo: ";
    e.display();


    e.redo_action();

    cout << "After redo: ";
    e.display();


    e.redo_action();

    cout << "After second redo: ";
    e.display();


    return 0;
}
