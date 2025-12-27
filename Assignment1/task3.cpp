#include <iostream>
using namespace std;

// to compile : g++ -std=c++11 -o task3 task3.cpp 
struct Process {
    int pid;
    int arrival;
    int burst;
    Process* next;
    Process(int id, int at, int bt) : pid(id), arrival(at), burst(bt), next(nullptr) {}
};

struct Queue {
    Process* front;
    Process* rear;
    Queue() : front(nullptr), rear(nullptr) {}

    void enqueue(Process* p) {
        if (isEmpty()) {
            rear = p;
            front = p;
        } else {
            rear->next = p;
            rear = rear->next;
        }
    }

    Process* dequeue() {
        if (isEmpty()) return nullptr;
        Process * dequeuedElement = front;
        front = front->next;
        if (isEmpty()) rear = nullptr;
        dequeuedElement->next = nullptr;
        return dequeuedElement;
    }

    bool isEmpty() {
        return front == nullptr;
    }
};

Process ** sortByArrivalTime(int n, Process** processes) {
    return processes;
}

// Enqueue each process as it arrives 
void roundRobinScheduling(int quantum, int n, Process** processes) {
    Queue q;
    processes = sortByArrivalTime(n, processes);

    for (int i = 0; i < n; i++) {
        Process * p = processes[i];
        q.enqueue(p);
    }

    Process *p;
    int time = 0;
    while (!q.isEmpty()) {
        if (q.front->arrival <= time) 
            p = q.dequeue();


        if (p->arrival <= time) {
            cout << time << " " << p->pid << endl;
            time += quantum;
            if (p->burst <= quantum) {
                time += p->burst - quantum;
            } else {
                p->burst -= quantum;
                if (p->burst > 0 && q.front->arrival <= time)
                    q.enqueue(p);
            }
        }
    }
}


int main() {
    int n, quantum;
    cin >> n >> quantum;

    Process** processes = new Process*[n];
    for (int i = 0; i < n; i++) {
        int pid, arrival, burst;
        cin >> pid >> arrival >> burst;
        processes[i] = new Process(pid, arrival, burst);
    }

    roundRobinScheduling(quantum, n, processes);
    // TODO: implement Round Robin scheduling using the queue and time quantum

    delete[] processes;
    return 0;
}