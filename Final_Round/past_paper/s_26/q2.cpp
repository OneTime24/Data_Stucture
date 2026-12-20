
#include <iostream>

using namespace std;

// ================= HEAPIFY DOWN =================

void heapifyDown(int arr[], int n, int i) {

    int largest = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {

        int tmp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = tmp;

        heapifyDown(arr, n, largest);
    }
}

// ================= BUILD MAX HEAP =================

void buildMaxHeap(int arr[], int n) {

    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyDown(arr, n, i);
    }
}

// ================= HEAPIFY UP =================

void heapifyUp(int arr[], int i) {

    if (i == 0) {
        return;
    }

    int parent = (i - 1) / 2;

    if (arr[i] > arr[parent]) {

        int tmp = arr[i];
        arr[i] = arr[parent];
        arr[parent] = tmp;

        heapifyUp(arr, parent);
    }
}

// ================= BUILD MAX HEAP USING UP =================

void buildMaxHeapUp(int arr[], int n) {

    for (int i = 1; i < n; i++) {
        heapifyUp(arr, i);
    }
}

// ================= DISPLAY HEAP =================

void display(int arr[], int n) {

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    cout << endl;
}

// ================= MAIN =================

int main() {

    int arr[] = {10, 20, 15, 30, 40, 50, 5};

    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "Original Array: ";
    display(arr, n);

    // Build using heapify down
    buildMaxHeap(arr, n);

    cout << "\nMax Heap using Heapify Down: ";
    display(arr, n);

    // Separate array for heapify up
    int arr2[] = {10, 20, 15, 30, 40, 50, 5};

    cout << "\nOriginal Array 2: ";
    display(arr2, n);

    // Build using heapify up
    buildMaxHeapUp(arr2, n);

    cout << "\nMax Heap using Heapify Up: ";
    display(arr2, n);

    return 0;
}
