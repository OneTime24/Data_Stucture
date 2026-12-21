
#include <iostream>
#include <stack>
#include <string>
using namespace std;


int precedence(char ch){

    if(ch=='^'){
        return 3;
    }

    if(ch=='*' || ch=='/' || ch=='%'){
        return 2;
    }

    if(ch=='+' || ch=='-'){
        return 1;
    }

    return 0;
}


string infixToPostfix(string infix){

    stack<char> s;

    string postfix="";

    for(int i=0; i<infix.length(); i++){

        char ch=infix[i];

        // Operand
        if((ch>='A' && ch<='Z') ||
           (ch>='a' && ch<='z') ||
           (ch>='0' && ch<='9')){

            postfix+=ch;
        }

        // Opening bracket
        else if(ch=='('){

            s.push(ch);
        }

        // Closing bracket
        else if(ch==')'){

            while(!s.empty() && s.top()!='('){

                postfix+=s.top();

                s.pop();
            }

            if(!s.empty()){
                s.pop();
            }
        }

        // Operator
        else{

            while(!s.empty() && s.top()!='(' &&
                  (precedence(s.top())>precedence(ch) ||
                  (precedence(s.top())==precedence(ch) && ch!='^'))){

                postfix+=s.top();

                s.pop();
            }

            s.push(ch);
        }
    }


    // Pop remaining operators
    while(!s.empty()){

        postfix+=s.top();

        s.pop();
    }

    return postfix;
}


int main(){

    string infix="A+B*C";

    cout<<"Infix: "<<infix<<endl;

    cout<<"Postfix: "<<infixToPostfix(infix)<<endl;

    return 0;
}
