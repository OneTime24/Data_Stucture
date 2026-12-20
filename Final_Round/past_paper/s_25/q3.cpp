#include <iostream>
using namespace std;

class heap {
private:
    int hep[100];
    int size;

public:
    heap() {
        size = 1;
    }

    void heapify(int i) {
        int largest = i;
        int left = 2 * i;
        int right = 2 * i + 1;

        if (left < size && hep[left] > hep[largest]) {
            largest = left;
        }
        if (right < size && hep[right] > hep[largest]) {
            largest = right;
        }

        if (largest != i) {
            int tmp = hep[i];
            hep[i] = hep[largest];
            hep[largest] = tmp;

            heapify(largest);
        }
    }

    // 1. Build max-heap from array
    void buildHeap(int arr[], int n) {
        size = n + 1;

        for (int i = 1; i <= n; i++) {
            hep[i] = arr[i - 1];
        }

        for (int i = n / 2; i >= 1; i--) {
            heapify(i);
        }
    }

    // 2. Extract maximum value in a single operation
    int extractMax() {
        if (size == 1) {
            cout << "Heap is empty" << endl;
            return -1;
        }

        int maxVal = hep[1];
        hep[1] = hep[size - 1];
        size--;
        heapify(1);

        return maxVal;
    }

    // 3, 4 & 5. Heap sort using extractMax, display sorted list, restore heap
    void heapSort() {
        int backup[100];
        int backupSize = size;

        // Save original heap order
        for (int i = 1; i < size; i++) {
            backup[i] = hep[i];
        }

        int n = size - 1;
        int sorted[100];

        // Fill from the end for ascending order
        for (int i = n - 1; i >= 0; i--) {
            sorted[i] = extractMax();
        }

        cout << "Sorted list: ";
        for (int i = 0; i < n; i++) {
            cout << sorted[i] << " ";
        }
        cout << endl;

        // Restore original heap
        size = backupSize;
        for (int i = 1; i < size; i++) {
            hep[i] = backup[i];
        }
    }

    void display() {
        for (int i = 1; i < size; i++) {
            cout << hep[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    int arr[] = {10, 5, 25, 15, 20};
    int n = 5;

    heap h1;
    h1.buildHeap(arr, n);

    cout << "Max Heap: ";
    h1.display();

    h1.heapSort();

    cout << "Heap After Sort (Restored): ";
    h1.display();
}