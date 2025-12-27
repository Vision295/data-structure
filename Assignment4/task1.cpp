// g++ -std=c++11 -o task1 task1.cpp
#include <iostream>
#include <queue>
#include "graph.h"


using namespace std;


int DFS(int node, int * marked, Stack &stack, 
    DoublyLinkedList &d, int ** matrix, int N) {
    marked[node - 1] = 1;
    d.append(node);

    // foreach non visited in adj matrix
    for (int j = 0; j < N; j++) {
        if (matrix[node - 1][j]) {
            if (!marked[j]) {
                DFS(j+1, marked, stack, d, matrix, N);
            }
        }
    }
    
    stack.push(node);
    return node;
}

DoublyLinkedList BFS(int node, int ** matrix, int N) {
    queue<int> q;
    int * marked = new int[N];
    for (int i = 0; i < N; i++) { marked[i] = 0; }
    DoublyLinkedList neighbors = DoublyLinkedList();
    marked[node - 1] = 1;
    q.push(node);
    neighbors.append(node);
    // foreach non visited in adj matrix
    while (!q.empty()) {
        int next = q.front(); q.pop();
        for (int j = 0; j < N; j++) {
            if (matrix[next - 1][j] && !marked[j]) {
                marked[j] = 1;
                neighbors.append(j + 1);
                q.push(j + 1);
            }
        }
    }
    neighbors.bubbleSort();
    return neighbors;
}


DoublyLinkedList* Graph::Kosaraju() {
    Stack s = Stack();
    DoublyLinkedList d = DoublyLinkedList();
    int * marked = new int[N];
    for (int i = 0; i < N; i++) {
        marked[i] = 0;
    }

    for (int i = 0; i < N; i++) {
        if (!marked[i])
            DFS(i + 1, marked, s, d, matrix, N);
    }


    DoublyLinkedList* result = new DoublyLinkedList[N];
    for (int i = 0; i < N; i++) 
        result[i] = DoublyLinkedList(); 
    
    for (int i = 0; i < N; i++) 
        marked[i] = 0;
    

    while(!s.isEmpty()) {
        int node = s.pop()->value;
        if (!marked[node - 1]) {
            DFS(node, marked, s, result[N_scc], rev_matrix, N);
            result[N_scc].bubbleSort();
            N_scc++;
        }
    }

    for (int i = 0; i < N_scc; i++) {
        int min = i;
        for (int j = i; j < N_scc; j++) {
            if (result[j].head && result[j].head->value < result[min].head->value) {
                min = j;
            }
        }
        DoublyLinkedList temp = result[i];
        result[i] = result[min];
        result[min] = temp;
    }

    delete[] marked;
    return result;
}


int main() {
    int N, M;
    cin >> N >> M;

    Graph g(N); 

    for (int i = 0; i < M; ++i) {
        int U, V;
        cin >> U >> V;
        g.addEdge(U - 1, V - 1, 1);
    }
    int s;
    cin >> s;

    DoublyLinkedList *result;
    result = g.Kosaraju();

    cout << g.N_scc << endl;
    for (int i = 0; i < g.N_scc; i++) {
        Node* temp = result[i].head;
        while (temp) {
            cout << temp->value << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    DoublyLinkedList neighbors = BFS(s, g.matrix, g.N);
    cout << neighbors.size << endl;
    while (neighbors.head) {
        cout << neighbors.head->value << " ";
        neighbors.head = neighbors.head->next;
    }
    cout << endl;

    return 0;
}
