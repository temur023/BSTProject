#pragma once
#include "BST.h"
#include "CircularQueue.h"
#include "VisitHistory.h"
#include "patient.h"

class HospitalSystem {
private:
    BST priorityPatients;
    CircularQueue normalQueue;
    VisitHistory history;
    int arrivalCounter;

public:
    HospitalSystem() : arrivalCounter(0) {}

    void registerPatient() {
        patient p;
        cout << "Enter ID: ";
        cin >> p.Id;
        cout << "Enter Full Name: ";
        cin.ignore();
        getline(cin, p.FullName);

        int sev;
        cout << "Enter severity (0=LOW, 1=MEDIUM, 2=HIGH): ";
        cin >> sev;
        if (sev>2) {
            cout<<"You have entered incorrect value!"<<endl;
            return registerPatient();
        }
        p.severity = static_cast<patient::Severity>(sev);

        p.ArrivalTime = ++arrivalCounter;

        priorityPatients.insert(p);
        normalQueue.enqueue(p);

        cout << "Patient registered successfully!\n\n";
    }

    void sendNextToDoctor() {
        try {
            patient p = priorityPatients.removeHighest();
            cout << "Sending patient to doctor: " << p.FullName << "\n";

            removeFromQueue(p);

            history.addPatient(p);
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }


    void showWaiting() {
        priorityPatients.displayDescending();
        normalQueue.display();
    }

    void showHistory() {
        history.display();
    }

    void removeFromQueue(const patient& target) {
        if (normalQueue.isEmpty()) return;

        CircularQueue temp;
        while (!normalQueue.isEmpty()) {
            patient current = normalQueue.dequeue();
            if (current.Id != target.Id) {
                temp.enqueue(current);
            }
        }
        normalQueue = temp;
    }

};
