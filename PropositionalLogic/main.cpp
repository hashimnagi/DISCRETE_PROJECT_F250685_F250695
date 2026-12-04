#include <iostream>
#include "LogicSystem.h"

using namespace std;

int main() {
    cout << "=====================================================" << endl;
    cout << "                 DISCRETE STRUCTURES                 " << endl;
    cout << "       PROPOSITIONAL LOGIC & INFERENCE SYSTEM        " << endl;
    cout << "=====================================================" << endl;

    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "--------------------- MAIN MENU ---------------------" << endl;
        cout << "1. Truth Table Generation & Classification" << endl;
        cout << "2. Logical Equivalence & De Morgan's Check" << endl;
        cout << "3. Normal Forms (DNF & CNF)" << endl;
        cout << "4. Rules of Inference & Argument Validity" << endl;
        cout << "0. Exit" << endl;
        cout << "-----------------------------------------------------" << endl;
        cout << "Enter your choice: ";

        choice = readInt();

        if (choice == 1) {
            runTruthTable();
        }
        else if (choice == 2) {
            runEquivalence();
        }
        else if (choice == 3) {
            runNormalForms();
        }
        else if (choice == 4) {
            runArgumentCheck();
        }
        else if (choice == 0) {
            cout << endl;
            cout << "Exiting program....." << endl;
        }
        else {
            cout << "Invalid menu option. Please try again." << endl;
        }
    }

    return 0;
}