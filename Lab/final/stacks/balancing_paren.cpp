


#include <iostream>
#include <stack>
#include <string>
using namespace std;



bool isbalanced(string str){


    stack<char> stk;
    for(char c:str){

        if(c=='(' ||c=='{' ||c=='['){

            stk.push(c);
        }else if(c==')'||c=='}'||c==']'){


            if(stk.empty()){
                return false;
            }


            char chartop=stk.top();
            stk.pop();

            if(c==')' && chartop!='(' || c=='}' && chartop!='{' ||c==']'&&chartop!='['){
                return false;
            }


        }

    }
    return stk.empty();
}




int main(){

    string tests[] = {"{[A+(B*C)]-D}", "(A+B)", "((A+B)", "A+B)", "{[}]"};


    for(string t: tests){

        cout<<t<<endl;
        if(isbalanced(t)){
            cout<<"Balanded..."<<endl;
        }else{
            cout<<"Not balanced..."<<endl;
        }
    }


}