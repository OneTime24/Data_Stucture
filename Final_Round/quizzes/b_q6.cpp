




#include <iostream>
using namespace std;

    //array class over here
int deleteMin() {
    if (size == 0) return -1; // fix 1: handle empty heap

    int minItem = heap[1];
    int last = heap[size];
    size--;

    int hole = 1;
    while (2 * hole <= size) {
        int child = 2 * hole;

        // fix 2: pick the smaller child if the right child exists
        if (child < size && heap[child + 1] < heap[child]) {
            child++;
        }

        if (heap[child] >= last) break;

        heap[hole] = heap[child];
        hole = child;
    }

    heap[hole] = last;
    return minItem;
}

int main(){

}