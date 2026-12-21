
#include <iostream>
#include <stack>
#include <string>
using namespace std;


int evaluate(string postfix){

    stack<int> s;

    for(int i=0; i<postfix.length(); i++){

        char ch=postfix[i];

        // If operand
        if(ch>='0' && ch<='9'){

            s.push(ch-'0');
        }

        // If operator
        else{

            int b=s.top();
            s.pop();

            int a=s.top();
            s.pop();

            int result;

            if(ch=='+'){
                result=a+b;
            }

            else if(ch=='-'){
                result=a-b;
            }

            else if(ch=='*'){
                result=a*b;
            }

            else if(ch=='/'){
                result=a/b;
            }

            else if(ch=='%'){
                result=a%b;
            }

            else{
                return -1;
            }

            s.push(result);
        }
    }

    return s.top();
}


int main(){

    string postfix="23*4+";

    cout<<"Postfix: "<<postfix<<endl;

    cout<<"Result: "<<evaluate(postfix)<<endl;

    return 0;
}
