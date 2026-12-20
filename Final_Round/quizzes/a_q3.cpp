#include <iostream>
#include <cmath>
using namespace std;

class MinHeap {
private:
    int heap[100];
    int n;

public:
    MinHeap() {
        n = 0;
    }

    void load(int arr[], int count) {
        n = count;
        for (int i = 1; i <= n; i++) {
            heap[i] = arr[i];
        }
    }

    void print() {
        for (int i = 1; i <= n; i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }

    // Part (a): insert with exchange count
    
    int insert(int x) {
        n++;
        heap[n] = x;

        int i = n;
        int swaps = 0;
        while (i > 1 && heap[i] < heap[i / 2]) {
            swap(heap[i], heap[i / 2]);
            i = i / 2;
            swaps++;
        }
        return swaps;
    }

    // Part (b): deleteMin showing hole movement
    int deleteMin() {
        if (n == 0) return -1;

        int minItem = heap[1];
        int last = heap[n];
        n--;

        int hole = 1;
        cout << "Hole moves: " << hole;

        while (2 * hole <= n) {
            int child = 2 * hole;
            if (child < n && heap[child + 1] < heap[child]) {
                child++;
            }
            if (heap[child] >= last) break;

            heap[hole] = heap[child];
            hole = child;
            cout << " -> " << hole;
        }

        heap[hole] = last;
        cout << endl;
        return minItem;
    }

    // Part (c): max exchanges for inserting into a heap of size k
    int maxExchanges(int totalNodes) {
        return (int)floor(log2(totalNodes));
    }
};

int main() {
    int initial[] = {0, 3, 5, 8, 9, 12, 10, 15, 17, 14, 13}; // index 0 unused
    MinHeap pq;

    // Part (a)
    pq.load(initial, 10);
    int swaps = pq.insert(4);
    cout << "Part (a) after insert(4): ";
    pq.print();
    cout << "Exchanges: " << swaps << "\n\n";

    // Part (b) on the original heap
    pq.load(initial, 10);
    cout << "Part (b) deleteMin():" << endl;
    int printed = pq.deleteMin();
    cout << "Job printed: " << printed << endl;
    cout << "Array after deleteMin(): ";
    pq.print();
    cout << endl;

    // Part (c)
    cout << "Part (c) max exchanges for 21 jobs: " << pq.maxExchanges(21) << endl;

    return 0;
}