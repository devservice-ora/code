#ifndef CONTACT_LIST_H
#define CONTACT_LIST_H

#include "ArrayListType.h"
#include "Contact.h"
#include <fstream>

using namespace std;

class ContactList : public ArrayListType<Contact> {
private:
    string filename;

public:
    explicit ContactList(string file = "contact_data.csv", int size = 200)
        : ArrayListType<Contact>(size), filename(move(file)) {}

    void loadFromCSV() {
        clearList();
        ifstream fin(filename);
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (!line.empty() && !isFull()) {
                insertEnd(Contact::fromCSV(line));
            }
        }
        fin.close();
    }

    void saveToCSV() const {
        ofstream fout(filename);
        for (int i = 0; i < length; ++i) {
            fout << list[i].toCSV() << "\n";
        }
        fout.close();
    }
};

#endif