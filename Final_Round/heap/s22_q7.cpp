

#include <iostream>
using namespace std;


bool isHeap(int arr[], int n) { // 1-indexed: arr[1..n]
    bool minOk = true, maxOk = true;

    for (int i = 1; i <= n / 2; i++) {
        int left = 2 * i;
        int right = 2 * i + 1;

        if (left <= n) {
            if (arr[i] > arr[left]) minOk = false;
            if (arr[i] < arr[left]) maxOk = false;
        }
        if (right <= n) {
            if (arr[i] > arr[right]) minOk = false;
            if (arr[i] < arr[right]) maxOk = false;
        }
    }
    return minOk || maxOk;
}


// b part


void heapify(int i){        //heapify down
        int largest=i;

        int left=2*i;
        int right=2*i+1;

        if(left<size && hep[left]>hep[largest]){
            largest=left;
        }
        if(right<size && hep[right]>hep[largest]){
            largest=right;
        }

        if(largest!=i){

            swap(hep[i],hep[largest]);
            
            heapify(largest);
        }
}



void update_val(int pos, int val){
    if(pos<1 || pos>=size){
        cout<<"Invalid position";
        return;
    }
    int old=hep[pos];

    hep[pos]=val;


    if(val>old){

        while(pos>1 && hep[pos]>hep[pos/2]){
            swap(hep[pos],hep[pos/2]);
            pos/=2;
        }

    }else{


        heapify(pos);
    }
}
int main(){


}