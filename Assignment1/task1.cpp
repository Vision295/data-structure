#include <iostream>
using namespace std;

// to compile : g++ -std=c++11 -o task1 task1.cpp 
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

struct List {
    Node* head;
    List() : head(nullptr) {}

    void append(int val) {
        Node* temp = head;
        if (head == nullptr) {
            head = new Node(val);
            return;
        }
        while (head->next != nullptr) {
            head = head->next;
        }
        head->next = new Node(val);
        head = temp;
    }

    void remove(int val) {
       Node * temp = head;
       if (head == nullptr) return;
       if (head->data == val) {
            Node* t = head;
            head = head->next;
            delete t;
            return;
       }
       while (head != nullptr) {
            Node* temp2 = head->next;
            if (temp2 == nullptr) {
                if (head->data == val) {
                    head = head->next;
                    delete temp;
                    return;
                } else {
                    head = temp;
                    return;
                }
            } else if (temp2->data == val) {
                head->next = temp2->next;
                delete temp2;
                head = temp;
                return;
            } else {
                head = head->next;
            }
       } 
       head = temp;
    }

    void print() {
        Node* temp = head;
        while (head != nullptr) {
            cout << head->data << " ";
            head = head->next;
        }
        cout << endl;
        head = temp;
    }
};

List unionList(List& l1, List& l2) {
    List l3 = List();

    Node* temp1 = l1.head;
    Node* temp2 = l2.head;

    while (l2.head != nullptr && l1.head != nullptr) {
        int a = l1.head->data;
        int b = l2.head->data;

        if (a < b) {
            l3.remove(a);
            l3.append(a);
            l1.head = l1.head->next;
        } else {
            l3.remove(b);
            l3.append(b);
            l2.head = l2.head->next;
        }
    }

    if (l2.head == nullptr) {
        while (l1.head != nullptr) {
            int a = l1.head->data;
            l3.append(a);
            l1.head = l1.head->next;
        }
    } else {
        while (l2.head != nullptr) {
            int b = l2.head->data;
            l3.append(b);
            l2.head = l2.head->next;
        }
    }

    l1.head = temp1;
    l2.head = temp2;
    return l3;
}

List intersectionList(List& l1, List& l2) {
    List l3 = List();

    Node* temp1 = l1.head;
    Node* temp2 = l2.head;

    while (l2.head != nullptr && l1.head != nullptr) {
        int a = l1.head->data;
        int b = l2.head->data;

        if (a == b) {
            l3.append(a);
            l2.head = l2.head->next;
        } else if (a < b) {
            l1.head = l1.head->next;
        } else {
            l2.head = l2.head->next;
        }
    }

    l1.head = temp1;
    l2.head = temp2;
    return l3;
}

List differenceList(List& l1, List& l2) {

    Node* temp2 = l2.head;

    while (l2.head != nullptr) {
        int b = l2.head->data;
        l1.remove(b);
        l2.head = l2.head->next;
    }

    l2.head = temp2;
    return l1;
}

int main() {
    int n, m, mode;
    cin >> n >> m >> mode;

    List l1, l2;
    for (int i = 0; i < n; i++) {
        int val; cin >> val;
        l1.append(val);
    }
    for (int j = 0; j < m; j++) {
        int val; cin >> val;
        l2.append(val);
    }

    Node* oldHead = l1.head;

    List result;
    if (mode == 0) result = unionList(l1, l2);
    else if (mode == 1) result = intersectionList(l1, l2);
    else if (mode == 2) result = differenceList(l1, l2);

    result.print();

    return 0;
}