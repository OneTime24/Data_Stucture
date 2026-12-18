// Given an array arr containing N integers (SIZE is total size). 
// Write a function to delete all instances of a specified number val. Pointer notations only—zero credit for indices
// , no extra array/data structure.
// Example: 4 1 3 4 8 0 5 6 4 7 with val = 4 → 1 3 8 0 5 6 7.

// Returns the new number of elements (N) after deletion


#include <iostream>
using namespace std;


int deleteAll(int *arr, int N, int val) {
    int *read = arr;
    int *write = arr;
    int *end = arr + N;

    while (read < end) {
        if (*read != val) {
            *write = *read;
            write++;
        }
        read++;
    }
    return write - arr; // new size (pointer subtraction gives element count)
}

int main(){

}