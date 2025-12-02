#include <iostream>
#include <stdexcept>

#include "patient.h"

//Managing Patient priority
class BST {
private:
    struct Node {
        patient data;
        Node* left;
        Node* right;
        Node(const patient& p):data(p),left(nullptr),right(nullptr){} //Creating a new node with patient and no children
    };
    //Getting address of the root node
    Node* root;
    //Comparing
    static bool isGreater(const patient& a, const patient& b) {
        if (a.severity > b.severity) {
            return true;
        }
        if (a.severity < b.severity) {
            return false;
        }
        //If severity level is equal then it will compare by time
        return a.ArrivalTime > b.ArrivalTime;
    }
public:
    //Creating a new empty tree
    BST():root(nullptr) {}

    void insert(const patient& p) {
        root = insertRec(root, p);
    }

    // Remove and return the highest-priority patient (rightmost node)
    patient removeHighest() {
        if (!root) throw runtime_error("No patients in BST");
        Node* parent = nullptr;
        Node* current = root;

        // go to rightmost node
        while (current->right) {
            parent = current;
            current = current->right;
        }

        patient highest = current->data;

        if (!parent) {
            // root is the only node or root has no right child
            root = current->left;
        } else {
            parent->right = current->left;
        }

        delete current;
        return highest;
    }
    void displayDescending() const {
        cout << "Patients by priority (High → Low):\n";
        displayRec(root);
    }

    void displayRec(Node* node) const {
        if (!node) return;
        displayRec(node->right);
        cout << "ID: " << node->data.Id
             << ", Name: " << node->data.FullName
             << ", Severity: " << severityToString(node->data.severity)
             << ", Arrival: " << node->data.ArrivalTime << "\n";
        displayRec(node->left);
    }


private:
    Node* insertRec(Node* node, const patient& p) {
        //inserting the patient into an empty node in the tree
        if (!node) return new Node(p);

        //if patient's severity is greater than the other patient's we are inserting it to the right subtree
        if (isGreater(p, node->data))node -> right = insertRec(node->right,p);

        else
            node->left = insertRec(node->left, p);
        return node;
    }
    //static because const cannot call non-static functions
    static string severityToString(patient::Severity s) {
        switch (s) {
            case patient::LOW: return "LOW";
            case patient::MEDIUM: return "MEDIUM";
            case patient::HIGH: return "HIGH";
        }
        return "UNKNOWN";
    }

};