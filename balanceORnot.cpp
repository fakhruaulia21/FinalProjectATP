#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
char stackArr [MAX];
int top = -1;

void push(char c) {
    stackArr[++top] = c;
}

void pop() {
    top--;
}

bool isEmpty() {
    return top == -1;
}

int main() {
    string input;
    cout << "Masukan String :";
    cin >> input;

    bool isBalanced = true;

    for (char c : input) {
       if (c == '(') {
        push (c);
}
        else if (c== ')') {
        if (isEmpty()){
            isBalanced = false;
            break;
            }
            pop();
    }
}
if (!isEmpty()) {      
    isBalanced = false;
}
if (isBalanced) {
    cout << "Balanced" << endl;
} else {
    cout << "Not Balanced" << endl;
}
return 0;
}