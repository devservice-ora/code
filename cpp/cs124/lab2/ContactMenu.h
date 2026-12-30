#ifndef CONTACT_MENU_H
#define CONTACT_MENU_H

#include "Menu.h"
#include "ContactList.h"

using namespace std;

class ContactMenu : public Menu {
private:
    ContactList* pList;

public:
    explicit ContactMenu(const string& file = "contact_data.csv")
        : Menu("Lab 2 - Student Contact Management") {
        pList = new ContactList(file);
    }

    ~ContactMenu() override {
        delete pList;
    }

    void displayMenu() const override {
        cout << "\n=== " << title << " ===\n"
             << "1. List of Contacts (with Sort)\n"
             << "2. View a Contact\n"
             << "3. Add New Contact\n"
             << "4. Edit Contact\n"
             << "5. Delete Contact\n"
             << "x. Exit & Save\n"
             << "Choice: ";
    }

    void doSortBy() {
        int s;
        cout << "Sort by: 1) ID  2) Last Name  3) Email: ";
        cin >> s;
        if (s == 1)
            pList->selectionSort([](const Contact& a, const Contact& b) { return a.getId() < b.getId(); });
        else if (s == 3)
            pList->selectionSort([](const Contact& a, const Contact& b) { return a.getEmail() < b.getEmail(); });
        else
            pList->selectionSort();
    }

    void doList() {
        doSortBy();
        cout << left << setw(5) << "ID"
             << setw(22) << "Name"
             << setw(14) << "Role"
             << setw(24) << "Email"
             << setw(15) << "Phone" << "\n"
             << string(80, '-') << "\n";
        pList->print();
    }

    void run() override {
        pList->loadFromCSV();
        char choice;
        do {
            displayMenu();
            cin >> choice;
            if (choice == '1') doList();
            else if (choice == '2') {
                int idx; cout << "Enter index (0-" << pList->listSize() - 1 << "): "; cin >> idx;
                Contact c;
                try {
                    pList->retrieveAt(idx, c);
                    cout << "Details: " << c.toCSV() << "\n";
                } catch (const exception& e) { cout << e.what() << "\n"; }
            }
            else if (choice == '3') {
                int id; string fn, ln, role, em, ph;
                cout << "ID First Last Role Email Phone: ";
                cin >> id >> fn >> ln >> role >> em >> ph;
                pList->insertEnd(Contact(id, fn, "", ln, role, "Ohlone", "", "", "", "CA", "", ph, "", em));
            }
            else if (choice == '4') {
                int idx; string em;
                cout << "Index to edit: "; cin >> idx;
                cout << "New Email: "; cin >> em;
                try {
                    Contact c; pList->retrieveAt(idx, c); c.setEmail(em); pList->replaceAt(idx, c);
                } catch (const exception& e) { cout << e.what() << "\n"; }
            }
            else if (choice == '5') {
                int idx; cout << "Index to delete: "; cin >> idx;
                try { pList->removeAt(idx); } catch (const exception& e) { cout << e.what() << "\n"; }
            }
            else if (choice == 'x' || choice == 'X') {
                pList->saveToCSV();
                cout << "Saved to contact_data.csv.\n";
            }
        } while (choice != 'x' && choice != 'X');
    }
};

#endif