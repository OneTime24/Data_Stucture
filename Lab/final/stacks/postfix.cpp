


#include <iostream>
#include <string>
#include <stack>



using namespace std;




int priority(char ch){

    if(ch=='+' || ch=='-'){
        return 1;
    }
    if(ch=='*' || ch=='/'){
        return 2;
    }


    return 0;
}

string topostfix(string str){

    string tmp="";
    stack<char> stk;


    for(char ch:str){

        if(ch>='0' && ch<='9'){
            tmp+=ch;
        }else{

            while(!stk.empty() && priority(stk.top())>=priority(ch)){
                tmp+=stk.top();
                stk.pop();
            }
            stk.push(ch);
        }

    }


    while(!stk.empty()){
        tmp+=stk.top();
        stk.pop();
    }

    return tmp;
    

}


int evaluate(string str){

    stack<int> stk;

    for(char c:str){

        if(c>='0' && c<='9'){
            stk.push(c-'0');
        }

        else{

            int b=stk.top();
            stk.pop();

            int a=stk.top();
            stk.pop();

            if(c=='+')
                stk.push(a+b);

            else if(c=='-')
                stk.push(a-b);

            else if(c=='*')
                stk.push(a*b);

            else if(c=='/')
                stk.push(a/b);
        }
    }

    return stk.top();
}



int main(){


string infix;

        cout<<"Enter infix expression: ";
        cin>>infix;

        string postfix=topostfix(infix);

        cout<<"Postfix: "<<postfix<<endl;

        cout<<"Result: "<<evaluate(postfix)<<endl;

        return 0;
}