
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;


class pateint{

    public:
    string name;
    string sign;
    int age;
    int arrival;
    int score;


    pateint(){
        name="";
        sign="";
        age=-1;
        arrival=-1;
        score=100;
    }

    pateint(string n, string s, int a, int arr){

        name=n;
        sign=s;
        age=a;
        arrival=arr;
        score=100;
    }
};


int calc_score(string s, int a, int arr){

    int res=100;

    if(s=="critical"){
        res=10;
    }

    if(arr<12){
        res-=10;
    }

    if(a>50){
        res-=10;
    }

    return res;
}


class hospital{

    pateint *pt[100];

    int size=0;

    public:


    void addpat(string n, string s , int a , int arr){

        pateint *tmp=new pateint(n,s,a,arr);

        size++;
        pt[size]=tmp;

        pt[size]->score=calc_score(s,a,arr);


        int i=size;

        // FIX: Use i instead of size while bubbling up.
        while(i>1 && pt[i/2]->score > pt[i]->score){

            swap(pt[i/2],pt[i]);
            i/=2;
        }
    }


    void update_condition(pateint *tmp, string s){

        tmp->sign=s;
        tmp->score=calc_score(tmp->sign,tmp->age,tmp->arrival);

        // FIX: Restore heap property after updating priority.
        int i=1;

        while(i<=size){

            int smallest=i;
            int left=2*i;
            int right=2*i+1;

            if(left<=size && pt[left]->score<pt[smallest]->score){
                smallest=left;
            }

            if(right<=size && pt[right]->score<pt[smallest]->score){
                smallest=right;
            }

            if(smallest==i){
                break;
            }

            swap(pt[i],pt[smallest]);
            i=smallest;
        }
    }


    void inc_priority(){

        for(int i=1;i<=size;i++){
            pt[i]->score-=10;
        }

        // FIX: Rebuild heap after changing all priorities.
        for(int i=size/2;i>=1;i--){

            int j=i;

            while(true){

                int smallest=j;
                int left=2*j;
                int right=2*j+1;

                if(left<=size && pt[left]->score<pt[smallest]->score){
                    smallest=left;
                }

                if(right<=size && pt[right]->score<pt[smallest]->score){
                    smallest=right;
                }

                if(smallest==j){
                    break;
                }

                swap(pt[j],pt[smallest]);
                j=smallest;
            }
        }
    }


    void display(){

        // FIX: Include the last element.
        for(int i=1;i<=size;i++){

            cout<<"Name: "<<pt[i]->name
                <<" \nAge: "<<pt[i]->age
                <<" \nCondition: "<<pt[i]->sign
                <<"\n Priority: "<<pt[i]->score<<endl;
        }
    }


    ~hospital(){

        // Free dynamically allocated patients.
        for(int i=1;i<=size;i++){
            delete pt[i];
        }
    }

};


int main(){

    hospital h1;

    h1.addpat("a","critical",55,8);
    h1.addpat("b","critical",10,20);
    h1.addpat("c","non critical",60,23);
    h1.addpat("d","non critical",55,11);

    h1.display();

}
