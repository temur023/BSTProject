#include <iostream>
#include "patient.h"

using namespace std;

const int MAX_QUEUE = 100;

class CircularQueue {
private:
    patient queue[MAX_QUEUE];  // array to store patients
    int front;
    int rear;

public:
    CircularQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() const {
        return front == -1;
    }

    bool isFull() const {
        return (rear + 1) % MAX_QUEUE == front;
    }

    void enqueue(const patient& p) {
        if (isFull()) {
            cout << "Normal queue is full! Cannot add patient: " << p.FullName << "\n";
            return;
        }
        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % MAX_QUEUE;
        }
        queue[rear] = p;
        cout << "Patient " << p.FullName << " added to normal queue.\n";
    }

    patient dequeue() {
        if (isEmpty()) {
            throw runtime_error("Normal queue is empty!");
        }
        patient p = queue[front];
        if (front == rear) {
            // Only one element, reset queue
            front = rear = -1;
        } else {
            front = (front + 1) % MAX_QUEUE;
        }
        return p;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Normal queue is empty.\n";
            return;
        }
        cout << "Patients in normal queue:\n";
        int i = front;
        while (true) {
            cout << "ID: " << queue[i].Id
                 << ", Name: " << queue[i].FullName
                 << ", Severity: " << queue[i].severity
                 << ", ArrivalTime: " << queue[i].ArrivalTime << "\n";
            if (i == rear) break;
            i = (i + 1) % MAX_QUEUE;
        }
    }
};
