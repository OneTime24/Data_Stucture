#include <iostream>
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

    // Part (b): print every parent-child violation and return count
    int checkViolations() {
        int violations = 0;
        for (int i = 1; i <= n / 2; i++) {
            int left = 2 * i;
            int right = 2 * i + 1;

            if (left <= n && heap[i] > heap[left]) {
                cout << "Violation: parent index " << i << " (" << heap[i]
                     << ") > left child index " << left << " (" << heap[left] << ")" << endl;
                violations++;
            }
            if (right <= n && heap[i] > heap[right]) {
                cout << "Violation: parent index " << i << " (" << heap[i]
                     << ") > right child index " << right << " (" << heap[right] << ")" << endl;
                violations++;
            }
        }
        return violations;
    }

    // Part (c): swap two indices to repair the heap
    void swapIndices(int i, int j) {
        swap(heap[i], heap[j]);
    }
};

int main() {
    int dump[] = {0, 2, 11, 4, 9, 7, 5, 8, 14, 6, 13}; // index 0 unused
    MinHeap triage;
    triage.load(dump, 10);

    // Part (b)
    cout << "=== Part (b): Check Violations ===" << endl;
    int count = triage.checkViolations();
    cout << "Total violations: " << count << "\n\n";

    // Part (c)
    cout << "=== Part (c): Repair by swapping index 2 and 9 ===" << endl;
    triage.swapIndices(2, 9);
    cout << "Repaired array: ";
    triage.print();
    cout << "Violations after repair: " << triage.checkViolations() << "\n\n";

    // Part (d): Array indices for skewed binary tree A, B, C, D, E
    cout << "=== Part (d): Skewed Binary Tree ===" << endl;
    int idxA = 1;
    int idxB = 2 * idxA;
    int idxC = 2 * idxA + 1;
    int idxD = 2 * idxC + 1;
    int idxE = 2 * idxD + 1;
    int largestIdx = idxE;
    int emptyCells = largestIdx - 5;

    cout << "A: " << idxA << ", B: " << idxB << ", C: " << idxC
         << ", D: " << idxD << ", E: " << idxE << endl;
    cout << "Largest index: " << largestIdx << endl;
    cout << "Empty cells (1.." << largestIdx << "): " << emptyCells << endl;

    return 0;
}