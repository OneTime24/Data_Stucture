// TASK 03 · 30%
// Campus help-desk simulator
// Use std::queue to model student requests. Each request has an ID, student name, and issue. Allow adding requests, 
// serving the next request, viewing the next request, and listing the current waiting count.

#include <iostream>
#include <queue>
#include <string>
using namespace std;


class student{

    public:

    string name;
    int id;
    string issue;

    student(string n, int i, string is){

        name=n;
        id=i;
        issue=is;
    }



};



class campus {


    queue<student> q1;

    public: 


    void add_req(string name, int id, string issue){

        // student *tmp=new student(name,id,issue);

        q1.push(student(name,id,issue));

    }
    
    void view_next(){

        cout<<(q1.front()).name<<" ID: "<<(q1.front()).id<<" ISSUE: "<<(q1.front()).name<<endl;
        return ;
    }
    void next_req(){
        if(q1.empty()){
            cout<<"QUEUE EMPTY..."<<endl;
            return ;
        }
        cout<<(q1.front()).name<<"request dequeueed.. Processing the next request... \n";
        q1.pop();
    }




    int list_count(){
        return q1.size();
    }
};
int main(){

    campus c1;

    c1.add_req("Ahmed",101,"Internet issue");
    c1.add_req("Sara",102,"Portal login problem");
    c1.add_req("Bilal",103,"Fee submission issue");
    c1.add_req("Fatima",104,"Lab system not working");

    cout<<"Current waiting requests: "<<c1.list_count()<<endl;

    cout<<"\nNext request:"<<endl;
    c1.view_next();

    cout<<"\nServing request:"<<endl;
    c1.next_req();

    cout<<"\nNext request:"<<endl;
    c1.view_next();

    cout<<"\nCurrent waiting requests: "<<c1.list_count()<<endl;

    cout<<"\nServing remaining requests:"<<endl;

    while(c1.list_count()>0){
        c1.next_req();
    }

    cout<<"\nCurrent waiting requests: "<<c1.list_count()<<endl;

    return 0;
}