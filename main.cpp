#include <iostream>
#include "HospitalSystem.h"
using namespace std;

int main() {
    HospitalSystem system;

    while (true) {
        cout << "\n===== Hospital Menu =====\n";
        cout << "1. Register Patient\n";
        cout << "2. Send Next Patient to Doctor\n";
        cout << "3. Show Waiting Patients\n";
        cout << "4. Show Visit History\n";
        cout << "5. Exit\n";
        cout << "Select option: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1: system.registerPatient(); break;
            case 2: system.sendNextToDoctor(); break;
            case 3: system.showWaiting(); break;
            case 4: system.showHistory(); break;
            case 5: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}
