
/*
    Max Heap method: O(n + k log n)
    Full sorting: O(n log n)

    We only extract the 5 largest elements instead of sorting
    the entire array, so we avoid unnecessary work.
*/

#include <iostream>
#include <algorithm>
using namespace std;

class heap{

    private:
    int arr[100];
    int size;

    public:

    heap(){
        size=1;
    }

    void insert(int val){

        arr[size]=val;
        int i=size;
        size++;

        while(i>1 && arr[i]>arr[i/2]){
            swap(arr[i],arr[i/2]);
            i=i/2;
        }
    }

    void heapifydown(int i){

        int largest=i;
        int left=2*i;
        int right=2*i+1;

        if(left<size && arr[left]>arr[largest]){
            largest=left;
        }

        if(right<size && arr[right]>arr[largest]){
            largest=right;
        }

        if(largest!=i){
            swap(arr[i],arr[largest]);
            heapifydown(largest);
        }
    }

    int remove(){

        if(size==1)
            return -1;

        int max=arr[1];

        arr[1]=arr[size-1];
        size--;

        heapifydown(1);

        return max;
    }

};

int main(){

    int scores[]={56,88,72,95,63,81,47,90,77,69,84,58,92,66,73};

    int n=15;

    heap h1;

    for(int i=0;i<n;i++){
        h1.insert(scores[i]);
    }

    cout<<"Top 5 Scores:"<<endl;

    for(int i=0;i<5;i++){
        cout<<h1.remove()<<endl;
    }

    return 0;
}
