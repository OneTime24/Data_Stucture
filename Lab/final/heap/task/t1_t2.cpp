


#include <iostream>
#include <algorithm>
#include <string>
#include <queue>
using namespace std;


class patient{
    public:
    string name;    
    int score;


    patient(){
        // name="nill";
        score=-1;
    }
    patient(string n, int a){
        name=n;
        score=a;
    }
};


class heap{

    private:

    patient pt[50];
    int size;

    public:


    heap(){
        size=1;
    }
    void insert(string n, int s){

        pt[size].name=n;
        pt[size].score=s;
        int i=size;

        size++;

        while(i>1 && pt[i].score>pt[i/2].score){
            swap(pt[i],pt[i/2]);
            i/=2;
            
        }

    }



    void heapifydown(int i){
        int largest=i;
        int left=2*i;
        int right=2*i+1;


        if(left<size && pt[left].score>pt[largest].score){
            largest=left;
        }

        if(right<size && pt[right].score>pt[largest].score){
            largest=right;
        }


        if(largest!=i){
            swap(pt[largest],pt[i]);

            heapifydown(largest);
        }
    }
    patient remove(){

        patient p=pt[1];

        pt[1]=pt[size-1];
        size--;

        heapifydown(1);


        return p;
    }



    void levelorder(){

        for(int i=1;i<size;i++){
            cout<<"Name: "<<pt[i].name<<" | Priotity: "<<pt[i].score<<" "<<endl;
        }
        cout<<endl;


    }

    


    void maxheapy(int arr[], int n, int i){
        int largest=i;
        int left=2*i;
        int right=2*i+1;


        if(left<=n && arr[left]<arr[largest]){
            largest=left;
        }

        if(right<=n && arr[right]<arr[largest]){
            largest=right;
        }


        if(largest!=i){
            swap(largest,i);
            maxheapy(arr,n,largest);
        }
    }


    void heapsort(int *arr, int n, int i){

        int size=n+1;


        while(size>1){

            swap(arr[1],arr[size]);
            size--;

            maxheapy(arr,size,1);
        }
    }

};

int main(){

    heap h1;

    h1.insert("Ahmed",4);
    h1.insert("Sara",9);
    h1.insert("Bilal",2);
    h1.insert("Fatima",7);
    h1.insert("Usman",9);
    h1.insert("Zainab",5);
    h1.insert("Omar",1);
    h1.insert("Hira",8);

    cout<<"Treatment Order:"<<endl;

    while(true){

        patient p=h1.remove();

        if(p.score==-1)
            break;

        cout<<p.name<<" - Urgency: "<<p.score<<endl;
    }

}