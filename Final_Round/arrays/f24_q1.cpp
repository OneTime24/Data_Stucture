// Shift the elements of the array s places to the right using pointers only.
// Example: 14 6 11 3 15 8 9, shift(2) → 8 9 14 6 11 3 15.

#include <iostream>
using namespace std;


int* shift_right(int arr[],int sz,int k){

    for(int i=0;i<k;i++){

    int tmp=*(arr+sz-1);

    for(int j=sz-1;j>0;j--){
        int x=*(arr+j);
        *(arr+j)=*(arr+j-1);
        *(arr+j-1)=x;
    }
    *(arr+0)=tmp;

    }

    return arr;

}


int* shift_left(int arr[], int sz, int k){

    for(int i=0; i<k; i++){

        int tmp = *(arr+0);

        for(int j=0; j<sz-1; j++){
            *(arr+j) = *(arr+j+1);
        }

        *(arr+sz-1) = tmp;
    }

    return arr;
}



int main(){

    int arr[5]={1,2,3,4,5};

    int *newarr=shift_right(arr,5,2);

    for(int i=0;i<5;i++){
        cout<<*(newarr+i)<<" ";
    }
    
}

