
#include <iostream>
using namespace std;

class MaxHeap {
    int arr[100];
    int size;

public:
    MaxHeap() {
        size = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == 100;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (arr[i] > arr[parent]) {
                swap(arr[i], arr[parent]);
                i = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int largest = i;

            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < size && arr[left] > arr[largest]) {
                largest = left;
            }

            if (right < size && arr[right] > arr[largest]) {
                largest = right;
            }

            if (largest == i) {
                break;
            }

            swap(arr[i], arr[largest]);

            i = largest;
        }
    }

    void insert(int x) {
        if (isFull()) {
            cout << "Heap is full\n";
            return;
        }

        arr[size] = x;

        heapifyUp(size);

        size++;
    }

    void deleteMax() {
        if (isEmpty()) {
            cout << "Heap is empty\n";
            return;
        }

        cout << "Deleted: " << arr[0] << endl;

        arr[0] = arr[size - 1];

        size--;

        if (size > 0) {
            heapifyDown(0);
        }
    }

    int getMax() {
        if (isEmpty()) {
            cout << "Heap is empty\n";
            return -1;
        }

        return arr[0];
    }

    void buildHeap(int a[], int n) {
        if (n > 100) {
            cout << "Too many elements\n";
            return;
        }

        size = n;

        for (int i = 0; i < n; i++) {
            arr[i] = a[i];
        }

        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }

    void display() {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

int main() {
    MaxHeap h;

    h.insert(40);
    h.insert(20);
    h.insert(60);
    h.insert(10);
    h.insert(50);

    cout << "Max Heap: ";
    h.display();

    cout << "Maximum: " << h.getMax() << endl;

    h.deleteMax();

    cout << "After deletion: ";
    h.display();

    int a[] = {4, 10, 3, 5, 1};

    h.buildHeap(a, 5);

    cout << "Built Heap: ";
    h.display();

    return 0;
}
