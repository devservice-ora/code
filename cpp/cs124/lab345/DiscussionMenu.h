#ifndef DISCUSSION_MENU_H
#define DISCUSSION_MENU_H

#include "Menu.h"
#include "Discussion.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"
#include <map>
#include <fstream>
#include <sstream>

using namespace std;

class DiscussionMenu : public Menu {
private:
    DoublyLinkedList<Discussion> list;
    HashTable<Discussion> hashTable;
    map<string, Discussion> subjectMap;
    string filename;

    void syncStructuresFromList() {
        hashTable.clear();
        subjectMap.clear();
        for (auto it = list.begin(); it != list.end(); ++it) {
            string key = (*it).getSubject();
            hashTable.insert(key, *it);
            subjectMap[key] = *it;
        }
    }

public:
    explicit DiscussionMenu(string file = "discussions.dat")
        : Menu("Labs 3-5 - Discussions (DLL, QuickSort, Hash, Map)"), filename(move(file)) {}

    void loadWithRetry() {
        while (true) {
            try {
                ifstream fin(filename);
                if (!fin.is_open()) {
                    throw DiscussionException("File Not Found: " + filename);
                }
                list.clear();
                string line;
                while (getline(fin, line)) {
                    if (line.empty()) continue;
                    istringstream ss(line);
                    string fn, ln, subj, dtStr, text;
                    if (!getline(ss, fn, '|') || !getline(ss, ln, '|') ||
                        !getline(ss, subj, '|') || !getline(ss, dtStr, '|') ||
                        !getline(ss, text, '|')) {
                        throw DiscussionException("Data Corruption detected in " + filename);
                    }
                    list.insertEnd(Discussion(fn, ln, subj, DateTime::fromCSVString(dtStr), text));
                }
                fin.close();
                syncStructuresFromList();
                cout << "Loaded " << list.size() << " discussions successfully.\n";
                break;
            } catch (const DiscussionException& e) {
                cerr << "[Error] " << e.what() << "\n";
                cout << "Retry with a different filename (or 'skip' to start empty): ";
                string nextFile;
                cin >> nextFile;
                if (nextFile == "skip") break;
                filename = nextFile;
            }
        }
    }

    void saveData() const {
        ofstream fout(filename);
        for (auto it = list.begin(); it != list.end(); ++it) {
            const Discussion& d = *it;
            fout << d.getFirstName() << "|" << d.getLastName() << "|"
                 << d.getSubject() << "|" << d.getPostDate().toCSVString() << "|"
                 << d.getDiscussionText() << "\n";
        }
        fout.close();
        cout << "Serialized discussions to " << filename << ".\n";
    }

    void displayMenu() const override {
        cout << "\n=== " << title << " ===\n"
             << "1. List / Sort (QuickSort) & Navigate (F/N/P/L)\n"
             << "2. View Details (O(1) Hash Table Lookup)\n"
             << "3. Add Discussion\n"
             << "4. Edit / Delete (Hash Table + DLL Sync)\n"
             << "x. Exit & Save\n"
             << "Choice: ";
    }

    void run() override {
        loadWithRetry();
        char choice;
        do {
            displayMenu();
            cin >> choice;
            if (choice == '1') {
                int field, dir;
                cout << "Sort by 1) Subject 2) Date 3) Author: "; cin >> field;
                cout << "Order 1) Asc 2) Desc: "; cin >> dir;
                bool asc = (dir == 1);
                list.quickSort([&](const Discussion& a, const Discussion& b) {
                    if (field == 2) return asc ? (a.getPostDate() < b.getPostDate()) : (a.getPostDate() > b.getPostDate());
                    if (field == 3) return asc ? (a.getLastName() < b.getLastName()) : (a.getLastName() > b.getLastName());
                    return asc ? (a.getSubject() < b.getSubject()) : (a.getSubject() > b.getSubject());
                });
                auto cur = list.moveFirst();
                while (cur) {
                    cout << "-> " << cur->data << "\n";
                    char nav;
                    cout << "[f=First, n=Next, p=Prev, l=Last, q=Quit Nav]: ";
                    cin >> nav;
                    if (nav == 'f') cur = list.moveFirst();
                    else if (nav == 'n') cur = list.moveNext();
                    else if (nav == 'p') cur = list.movePrevious();
                    else if (nav == 'l') cur = list.moveLast();
                    else break;
                }
            } else if (choice == '2') {
                cin.ignore();
                string subj;
                cout << "Subject to view: "; getline(cin, subj);
                Discussion* found = hashTable.find(subj);
                if (found) {
                    cout << *found << "\nText: " << found->getDiscussionText() << "\n";
                } else {
                    cout << "Not found.\n";
                }
            } else if (choice == '3') {
                cin.ignore();
                string fn, ln, subj;
                cout << "Author First Last: "; cin >> fn >> ln; cin.ignore();
                cout << "Subject: "; getline(cin, subj);
                string text = Discussion::readMultilineInput();
                Discussion d(fn, ln, subj, DateTime::now(), text);
                list.insertEnd(d);
                hashTable.insert(subj, d);
                subjectMap[subj] = d;
            } else if (choice == '4') {
                cin.ignore();
                string subj;
                cout << "Subject to delete: "; getline(cin, subj);
                if (hashTable.remove(subj)) {
                    subjectMap.erase(subj);
                    for (auto it = list.begin(); it != list.end(); ++it) {
                        if ((*it).getSubject() == subj) {
                            list.removeNode(it.getNode());
                            break;
                        }
                    }
                    cout << "Deleted from HashTable, Map, and LinkedList.\n";
                } else {
                    cout << "Subject not found.\n";
                }
            } else if (choice == 'x' || choice == 'X') {
                saveData();
            }
        } while (choice != 'x' && choice != 'X');
    }
};

#endif