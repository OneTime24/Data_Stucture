
// Write a recursive function that tells whether an integer array is a min-heap or not:

#include <iostream>
using namespace std;


bool isMinHeapArr(int arr[], int n, int i = 0) { // 0-indexed
    if (i >= n) return true;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[i] > arr[left]) return false;
    if (right < n && arr[i] > arr[right]) return false;

    return isMinHeapArr(arr, n, left) && isMinHeapArr(arr, n, right);
}
int main(){

}