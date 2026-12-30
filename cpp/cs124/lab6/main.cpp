#include <iostream>
#include "LoginMenu.h"
#include "ContactMenu.h"
#include "DiscussionMenu.h"
#include "AssignmentMenu.h"

using namespace std;

int main() {
    int labChoice;
    do {
        cout << "\n====================================\n"
             << " CS-124 Data Structures Lab Suite\n"
             << "====================================\n"
             << "1. Lab 1 - User Account Management\n"
             << "2. Lab 2 - Student Contact Management\n"
             << "3. Labs 3-5 - Discussions (DLL/Hash/Map)\n"
             << "4. Lab 6 - Grade Book (Binary Tree)\n"
             << "0. Quit\n"
             << "Select Lab: ";
        cin >> labChoice;

        switch (labChoice) {
            case 1: { LoginMenu m; m.run(); break; }
            case 2: { ContactMenu m; m.run(); break; }
            case 3: { DiscussionMenu m; m.run(); break; }
            case 4: { AssignmentMenu m; m.run(); break; }
            case 0: cout << "Exiting.\n"; break;
            default: cout << "Invalid selection.\n";
        }
    } while (labChoice != 0);

    return 0;
}