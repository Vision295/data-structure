#pragma once
static constexpr int MAX_VERTEX = 500;


struct Node {
    int value;
    Node* prev;
    Node* next;
    Node(int v) : value(v), prev(nullptr), next(nullptr) {}
};

struct Stack {
    Node* top;
    Stack() : top(nullptr) {};

    void push(int value) {
        Node * newNode = new Node(value);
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


struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int size;

    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    void append(int v) {
        Node* n = new Node(v);
        size++;

        if (!head) {
            head = tail = n;
            return;
        }

        tail->next = n;
        n->prev = tail;
        tail = n;
    }

    void remove(Node* n) {
        if (!n) return;

        if (n == head) head = n->next;
        if (n == tail) tail = n->prev;

        if (n->prev) n->prev->next = n->next;
        if (n->next) n->next->prev = n->prev;
        size--;
        delete n;
    }

    void bubbleSort() {
        if (!head) return;

        bool swapped;
        do {
            swapped = false;
            Node* cur = head;

            while (cur && cur->next) {
                if (cur->value > cur->next->value) {
                    int tmp = cur->value;
                    cur->value = cur->next->value;
                    cur->next->value = tmp;
                    swapped = true;
                }
                cur = cur->next;
            }
        } while (swapped);
    }
};


class Graph {
public:
    Graph(int n_nodes) : N(n_nodes), N_scc(0) {
        matrix = new int*[N];
        rev_matrix = new int*[N];
        for (int i = 0; i < N; i++) {
            matrix[i] = new int[N];
            rev_matrix[i] = new int[N];
            for (int j = 0; j < N; j++) {
                matrix[i][j] = 0; 
                rev_matrix[i][j] = 0; 
            }
        }
    }

    void addEdge(int s_index, int d_index, int cost) {
        matrix[s_index][d_index] = cost;
        rev_matrix[d_index][s_index] = cost;
    }


    DoublyLinkedList* Kosaraju();
    int N_scc;
    int N;
    int** matrix;
    int** rev_matrix;
};
