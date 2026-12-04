#include "GraphTheory.h"

int main() {
    cout << "===============================================" << endl;
    cout << "----------   DISCRETE STRUCTURES    -----------" << endl;
    cout << "---------  QUESTION 2: GRAPH THEORY  ----------" << endl;
    cout << "===============================================" << endl;
    int choice = 0;
    // Keep asking until the user enters exactly 1, 2 or 3.
    while (choice < 1 || choice > 3) {
        cout << "Choose graph:\n1) Test Graph 1\n2) Test Graph 2\n3) Enter custom graph\nChoice: ";
        cin >> choice;
        if (badInput()) {
            if (cin.eof())
                return 0;
            choice = 0;
        }
        if (choice < 1 || choice > 3)
            cout << "Invalid choice. Please enter 1, 2 or 3." << endl;
    }
    bool g1 = (choice == 1), g2 = (choice == 2);
    Graph graph = g1 ? testGraph1() : (g2 ? testGraph2() : readCustomGraph());
    if (graph.n == 0)
        return 0;
    showMatrix(graph);
    int option;
    do {
        cout << "\nMENU\n1. Part (a): check/fix bipartite graph\n2. Part (b): make bipartite graph Hamiltonian\n3. Part (c): Kruskal MST\n0. Exit\nChoose: ";
        cin >> option;
        if (badInput())
            option = cin.eof() ? 0 : -1;
        switch (option) {
        case 1: partA(graph);
            break;
        case 2: partB(graph);
            break;
        case 3: partC(graph, g1, g2);
            break;
        case 0: cout << "Goodbye." << endl;
            break;
        default: cout << "Invalid menu choice." << endl;
        }
    } while (option != 0);

    system("pause");
    return 0;
}