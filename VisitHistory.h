#include <iostream>

#include "patient.h"
using namespace std;
struct HistoryNode {
    patient data;
    HistoryNode* next;
    HistoryNode(const patient& p) : data(p), next(nullptr) {}
};

class VisitHistory {
private:
    HistoryNode* head;
    HistoryNode* tail;

public:
    VisitHistory() : head(nullptr), tail(nullptr) {}

    void addPatient(const patient& p) {
        HistoryNode* newNode = new HistoryNode(p);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void display() const {
        HistoryNode* current = head;
        cout << "Patient Visit History:\n";
        while (current) {
            cout << "ID: " << current->data.Id
                 << ", Name: " << current->data.FullName
                 << ", Severity: " << current->data.severity
                 << ", ArrivalTime: " << current->data.ArrivalTime << "\n";
            current = current->next;
        }
    }
};
