// 📝 Task 4 — Palindrome Checker
// Bonus
// Read a string, push all characters onto a stack, then compare the popped characters with the original.
//  Report whether it's a palindrome. Ignore spaces and case (e.g., "A man a plan a canal Panama" ✔).



#include <iostream>
#include <stack>
#include <string>

#include <cctype>
using namespace std;

bool isPalindrome(string str){

    stack<char> stk;
    string temp="";

    // Remove spaces and convert to lowercase
    for(char c:str){

        if(c!=' '){
            temp+=tolower(c);
            stk.push(tolower(c));
        }
    }

    // Compare popped characters with original string
    for(int i=0;i<temp.length();i++){

        if(stk.top()!=temp[i]){
            return false;
        }

        stk.pop();
    }

    return true;
}


int main(){

    string str;

    cout<<"Enter a string: ";
    getline(cin,str);

    if(isPalindrome(str)){
        cout<<"Palindrome"<<endl;
    }else{
        cout<<"Not a palindrome"<<endl;
    }

    return 0;
}
