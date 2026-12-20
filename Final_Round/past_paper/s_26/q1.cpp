
#include <iostream>
using namespace std;

// ================= TREE NODE =================

class treeNode {
public:
    int data;
    treeNode* left;
    treeNode* right;

    treeNode(int v) {
        data = v;
        left = nullptr;
        right = nullptr;
    }
};

// ================= QUEUE NODE =================

class queueNode {
public:
    treeNode* data;
    queueNode* next;

    queueNode(treeNode* v) {
        data = v;
        next = nullptr;
    }
};

// ================= QUEUE =================

class Queue {
private:
    queueNode* front;
    queueNode* rear;
    int size;

public:
    Queue() {
        front = nullptr;
        rear = nullptr;
        size = 0;
    }

    void enQueue(treeNode* v) {
        queueNode* n = new queueNode(v);

        if (rear == nullptr) {
            front = n;
            rear = n;
        }
        else {
            rear->next = n;
            rear = n;
        }

        size++;
    }

    treeNode* deQueue() {
        if (front == nullptr) {
            return nullptr;
        }

        queueNode* tmp = front;
        treeNode* val = tmp->data;

        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete tmp;
        size--;

        return val;
    }

    int getQueueSize() {
        return size;
    }

    ~Queue() {
        while (front != nullptr) {
            deQueue();
        }
    }
};

// ================= LINKED LIST NODE =================

class linkedListNode {
public:
    treeNode* data;
    linkedListNode* next;

    linkedListNode(treeNode* v) {
        data = v;
        next = nullptr;
    }
};

// ================= LINKED LIST =================

class linkedList {
private:
    linkedListNode* head;

public:
    linkedList() {
        head = nullptr;
    }

    void insertionAtEnd(treeNode* v) {
        linkedListNode* n = new linkedListNode(v);

        if (head == nullptr) {
            head = n;
            return;
        }

        linkedListNode* tmp = head;

        while (tmp->next != nullptr) {
            tmp = tmp->next;
        }

        tmp->next = n;
    }

    linkedListNode* getHead() {
        return head;
    }

    ~linkedList() {
        linkedListNode* tmp;

        while (head != nullptr) {
            tmp = head;
            head = head->next;
            delete tmp;
        }
    }
};

// ================= TOTAL LEVELS =================

int totalLevelsInTree(treeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int lhs = totalLevelsInTree(root->left);
    int rhs = totalLevelsInTree(root->right);

    if (lhs > rhs) {
        return 1 + lhs;
    }
    else {
        return 1 + rhs;
    }
}

// ================= STORE LEVEL BY LEVEL =================

void storeLevelByLevel(treeNode* node, linkedList*& level) {
    if (node == nullptr) {
        level = nullptr;
        return;
    }

    // Create array of linked lists
    int levels = totalLevelsInTree(node);
    level = new linkedList[levels];

    // Level order traversal
    Queue q;
    q.enQueue(node);

    int currentLevel = 0;

    while (q.getQueueSize() > 0) {

        int nodesInLevel = q.getQueueSize();

        for (int i = 0; i < nodesInLevel; i++) {

            treeNode* curr = q.deQueue();

            level[currentLevel].insertionAtEnd(curr);

            if (curr->left != nullptr) {
                q.enQueue(curr->left);
            }

            if (curr->right != nullptr) {
                q.enQueue(curr->right);
            }
        }

        currentLevel++;
    }
}

// ================= LEVEL MEAN =================

int levelMean(linkedList* level, int totalLevels) {

    int lvl;

    cout << "Enter level number (0 to "
         << totalLevels - 1 << "): ";

    cin >> lvl;

    if (lvl < 0 || lvl >= totalLevels) {
        cout << "Invalid level number!\n";
        return 0;
    }

    linkedListNode* tmp = level[lvl].getHead();

    int sum = 0;
    int count = 0;

    while (tmp != nullptr) {

        sum = sum + tmp->data->data;
        count++;

        tmp = tmp->next;
    }

    if (count == 0) {
        return 0;
    }

    return sum / count;
}

// ================= PRINT LEVELS =================

void printLevels(linkedList* level, int totalLevels) {

    for (int i = 0; i < totalLevels; i++) {

        cout << "Level " << i << ": ";

        linkedListNode* tmp = level[i].getHead();

        while (tmp != nullptr) {
            cout << tmp->data->data << " ";
            tmp = tmp->next;
        }

        cout << endl;
    }
}

// ================= MAIN =================

int main() {

    // Creating tree manually

    treeNode* root = new treeNode(10);

    root->left = new treeNode(20);
    root->right = new treeNode(30);

    root->left->left = new treeNode(40);
    root->left->right = new treeNode(50);

    root->right->left = new treeNode(60);
    root->right->right = new treeNode(70);

    /*
                10
               /  \
             20    30
            / \    / \
           40  50 60  70
    */

    // Calculate total levels
    int levels = totalLevelsInTree(root);

    cout << "Total levels: " << levels << endl;

    // Store nodes level by level
    linkedList* level = nullptr;

    storeLevelByLevel(root, level);

    // Display levels
    cout << "\nNodes level by level:\n";

    printLevels(level, levels);

    // Calculate mean of selected level
    int mean = levelMean(level, levels);

    cout << "Mean of selected level: " << mean << endl;

    // Delete dynamically allocated linked lists
    delete[] level;

    return 0;
}
