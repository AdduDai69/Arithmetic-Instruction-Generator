#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

string infixToPostfix(string infix) {
    stack<char> s;
    string postfix;

    for (char ch : infix) {
        if (isalnum(ch))
            postfix += ch;
        else if (ch == '(')
            s.push(ch);
        else if (ch == ')') {
            while (!s.empty() && s.top() != '(') {
                postfix += s.top();
                s.pop();
            }
            if (!s.empty()) s.pop();
        }
        else {
            while (!s.empty() && precedence(s.top()) >= precedence(ch)) {
                postfix += s.top();
                s.pop();
            }
            s.push(ch);
        }
    }

    while (!s.empty()) {
        postfix += s.top();
        s.pop();
    }

    return postfix;
}

struct TAC {
    string res, op1, op2;
    char op;
};

int main() {

    string expr;
    cout << "Enter Expression: ";
    cin >> expr;

    string postfix = infixToPostfix(expr);

    cout << "\nPostfix : " << postfix << endl;

    vector<TAC> code;
    stack<string> st;
    int temp = 1;

    // Generate Three Address Code
    for (char ch : postfix) {
        if (isalnum(ch)) {
            st.push(string(1, ch));
        }
        else {
            string b = st.top(); st.pop();
            string a = st.top(); st.pop();

            string t = "T" + to_string(temp++);

            code.push_back({t, a, b, ch});

            st.push(t);
        }
    }

    // ------------------ 3 Address ------------------
    cout << "\n===== THREE ADDRESS CODE =====\n";

    for (auto x : code)
        cout << x.res << " = " << x.op1 << " " << x.op << " " << x.op2 << endl;

    // ------------------ 2 Address ------------------
    cout << "\n===== TWO ADDRESS CODE =====\n";

    for (auto x : code) {
        cout << "MOV " << x.res << ", " << x.op1 << endl;

        switch (x.op) {
        case '+':
            cout << "ADD " << x.res << ", " << x.op2 << endl;
            break;
        case '-':
            cout << "SUB " << x.res << ", " << x.op2 << endl;
            break;
        case '*':
            cout << "MUL " << x.res << ", " << x.op2 << endl;
            break;
        case '/':
            cout << "DIV " << x.res << ", " << x.op2 << endl;
            break;
        }
    }

    // ------------------ 1 Address ------------------
    cout << "\n===== ONE ADDRESS CODE =====\n";

    for (auto x : code) {
        cout << "LOAD " << x.op1 << endl;

        switch (x.op) {
        case '+':
            cout << "ADD " << x.op2 << endl;
            break;
        case '-':
            cout << "SUB " << x.op2 << endl;
            break;
        case '*':
            cout << "MUL " << x.op2 << endl;
            break;
        case '/':
            cout << "DIV " << x.op2 << endl;
            break;
        }

        cout << "STORE " << x.res << endl;
    }

    // ------------------ 0 Address ------------------
    cout << "\n===== ZERO ADDRESS CODE =====\n";

    for (auto x : code) {
        cout << "PUSH " << x.op1 << endl;
        cout << "PUSH " << x.op2 << endl;

        switch (x.op) {
        case '+':
            cout << "ADD" << endl;
            break;
        case '-':
            cout << "SUB" << endl;
            break;
        case '*':
            cout << "MUL" << endl;
            break;
        case '/':
            cout << "DIV" << endl;
            break;
        }

        cout << "POP " << x.res << endl;
    }

    return 0;
}