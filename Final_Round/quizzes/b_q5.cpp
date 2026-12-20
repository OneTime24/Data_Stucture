#include <iostream>
#include <cmath>
using namespace std;

int heap[100];
int n = 0;          // current number of orders
int totalSwaps = 0;

// Insert a new order into the min-heap (index 0 unused)
void insert(int x) {
    n++;
    heap[n] = x;

    int i = n;
    while (i > 1 && heap[i] < heap[i / 2]) {
        swap(heap[i], heap[i / 2]);
        i = i / 2;
        totalSwaps++;
    }
}

void printHeap() {
    cout << "[-";
    for (int i = 1; i <= n; i++) {
        cout << ", " << heap[i];
    }
    cout << "]" << endl;
}

int main() {
    // Part (a): Insert orders and show array after each step
    int orders[] = {30, 25, 40, 10, 20, 5};
    for (int i = 0; i < 6; i++) {
        insert(orders[i]);
        cout << "After " << orders[i] << ": ";
        printHeap();
    }
    cout << "Total swaps: " << totalSwaps << endl;

    // Part (b)(i): Two most urgent orders (indices 1, and min of 2 & 3)
    int first = heap[1];
    int second = (heap[2] < heap[3]) ? heap[2] : heap[3];
    cout << "Two most urgent: " << first << ", " << second << endl;

    // Part (b)(ii): For 12 orders, largest key is in leaf indices 7..12
    int count = 12;
    cout << "Largest key range (n=12): indices " << (count / 2 + 1) << " to " << count << endl;

    // Part (c): Height bounds (edge-based: single node = height 0)
    int h = 4;
    cout << "Height 4 -> min: " << pow(2, h) << ", max: " << (pow(2, h + 1) - 1) << endl;
    cout << "100 orders -> height: " << (int)floor(log2(100)) << endl;

    return 0;
}