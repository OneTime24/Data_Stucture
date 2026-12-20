



#include <iostream>
using namespace std;


class arra{

    public:

    int *arr;
    int sz;
    int len;
    int *curr;

    arra(int z){
        arr=new int[z];
        sz=z;

        len=0;
        curr=arr;

    }

void insertvalid(int pos, int val){

    if(len == sz){
        cout << "Array is full...";
        return;
    }

    if(pos < 0 || pos > len){
        cout << "Invalid position...";
        return;
    }

    curr = arr + len;

    for(int i = len; i > pos; i--){
        arr[i] = arr[i-1];
    }

    arr[pos] = val;
    len++;
}

void display(){
    for(int i=0;i<len;i++){
        cout<<arr[i]<<" ";
    }
}


void reverse(){
    int i=0;
    int j=len-1;

    while(i<j){

        swap(*(arr+i),*(arr+j));
        i++;
        j--;
    }
}

};


int main(){

    
    arra a(10);

    a.insertvalid(0,10);
    a.insertvalid(1,10);
    a.insertvalid(2,10);
    a.insertvalid(3,10);
    a.insertvalid(0,5);
    a.insertvalid(1,7);

    a.display();



}