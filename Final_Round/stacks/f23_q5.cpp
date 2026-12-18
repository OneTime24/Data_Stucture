#include <iostream>
#include <stack>
using namespace std;

int evaluatePostfix(string expr) {

    stack<int> s;

    for(int i=0; i<expr.length(); i++) {

        char ch = expr[i];

        if(ch >= '0' && ch <= '9') {
            s.push(ch-'0');
        }
        else {

            int op2 = s.top();
            s.pop();

            int op1 = s.top();
            s.pop();

            if(ch == '+')      s.push(op1 + op2);
            else if(ch == '-') s.push(op1 - op2);
            else if(ch == '*') s.push(op1 * op2);
            else if(ch == '/') s.push(op1 / op2);
            else if(ch == '^') {
                int res = 1;
                for(int k=0; k<op2; k++)
                    res *= op1;

                s.push(res);
            }
        }
    }

    return s.top();
}