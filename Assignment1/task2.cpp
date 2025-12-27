#include <iostream>
#include <string>
using namespace std;

// to compile : g++ -std=c++11 -o task2 task2.cpp 
struct Node {
    string expr;
    int prec;
    Node* next;
    Node(string e, int p) : expr(e), prec(p), next(nullptr) {}
};

struct Stack {
    Node* top;
    Stack() : top(nullptr) {};

    void push(string expr, int prec) {
        Node * newNode = new Node(expr, prec);
        newNode->next = top;
        top = newNode;
    }

    Node* pop() {
        if (top == nullptr) return nullptr;
        Node * tempNode = top;
        top = top->next;
        return tempNode;
    }

    bool isEmpty() {
        return top == nullptr;
    }
};

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

string postfixToInfix(string postfix) {
    Stack s;
    for (char c: postfix) {
        if (!precedence(c)) {
            s.push(string("") + c, 0);
        } else {
            Node* a = s.pop();
            Node* b = s.pop();

            if ((a->prec < precedence(c) || (c == '/' && sizeof(a->expr) > 1) || (c == '-' && sizeof(a->expr) > 1)) && a->prec != 0) {
                a->expr = '(' + a->expr + ')';
            }
            if (b->prec < precedence(c) && b->prec != 0) {
                b->expr = '(' + b->expr + ')';
            }

            s.push(
                b->expr + c + a->expr,
                precedence(c)
            );
            delete a;
            delete b;
        }

    }
    return s.pop()->expr;
}

int main() {
    string postfix;
    cin >> postfix;

    string infix = postfixToInfix(postfix);
    cout << infix << endl;

    return 0;
}
