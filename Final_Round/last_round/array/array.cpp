
#include <iostream>
#include <algorithm>
using namespace std;

class linearList{

    private:
    int arr[100];
    int len;

    public:

    linearList(){
        len=0;
    }

    void insert(int pos, int val){

        if(len==100 || pos<0 || pos>len){
            cout<<"Invalid Position\n";
            return;
        }

        for(int i=len; i>pos; i--){
            arr[i]=arr[i-1];
        }

        arr[pos]=val;
        len++;
    }


    void insertEnd(int val){

        if(len==100){
            cout<<"List Full\n";
            return;
        }

        arr[len]=val;
        len++;
    }


    void deletion(int pos){

        if(pos<0 || pos>=len){
            cout<<"Invalid Position\n";
            return;
        }

        for(int i=pos; i<len-1; i++){
            arr[i]=arr[i+1];
        }

        len--;
    }


    int search(int val){

        for(int i=0; i<len; i++){

            if(arr[i]==val){
                return i;
            }
        }

        return -1;
    }


    void update(int pos, int val){

        if(pos<0 || pos>=len){
            cout<<"Invalid Position\n";
            return;
        }

        arr[pos]=val;
    }


    void reverse(){

        int i=0;
        int j=len-1;

        while(i<j){

            swap(arr[i],arr[j]);

            i++;
            j--;
        }
    }


    void sortList(){

        for(int i=0; i<len-1; i++){

            for(int j=0; j<len-i-1; j++){

                if(arr[j]>arr[j+1]){
                    swap(arr[j],arr[j+1]);
                }
            }
        }
    }


    int binarySearch(int val){

        int low=0;
        int high=len-1;

        while(low<=high){

            int mid=(low+high)/2;

            if(arr[mid]==val){
                return mid;
            }

            else if(val<arr[mid]){
                high=mid-1;
            }

            else{
                low=mid+1;
            }
        }

        return -1;
    }


    int getLength(){
        return len;
    }


    void display(){

        for(int i=0; i<len; i++){
            cout<<arr[i]<<" ";
        }

        cout<<endl;
    }

};


int main(){

    linearList l1;

    l1.insertEnd(10);
    l1.insertEnd(20);
    l1.insertEnd(30);
    l1.insertEnd(40);

    cout<<"Original List: ";
    l1.display();


    l1.insert(2,25);

    cout<<"After Insertion: ";
    l1.display();


    l1.deletion(1);

    cout<<"After Deletion: ";
    l1.display();


    cout<<"Searching 30: ";
    cout<<l1.search(30)<<endl;


    l1.update(0,100);

    cout<<"After Update: ";
    l1.display();


    l1.reverse();

    cout<<"After Reverse: ";
    l1.display();


    l1.sortList();

    cout<<"After Sorting: ";
    l1.display();


    cout<<"Binary Search 30: ";
    cout<<l1.binarySearch(30)<<endl;

    return 0;
}
