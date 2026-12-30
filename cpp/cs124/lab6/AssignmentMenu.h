#ifndef ASSIGNMENT_MENU_H
#define ASSIGNMENT_MENU_H

#include "Menu.h"
#include "BinaryTree.h"
#include "Assignment.h"
#include <vector>
#include <map>
#include <fstream>
#include <iomanip>

using namespace std;

class AssignmentMenu : public Menu {
private:
    BinaryTree<Assignment> tree;
    vector<Assignment> records;
    string dataFile;

    map<string, double> groupWeights = {
        {"Participation", 10.0},
        {"Quizzes", 10.0},
        {"Labs", 30.0},
        {"Midterm", 20.0},
        {"Final Exam", 30.0}
    };

    void rebuildTree() {
        tree.setRoot(Assignment("ROOT", "Course", "Fall 2023 CS-124-03"));
        auto root = tree.getRoot();
        BinaryTree<Assignment>::Node* lastBranch = root;
        for (const auto& a : records) {
            if (!lastBranch->left) lastBranch = tree.attachLeft(lastBranch, a);
            else lastBranch = tree.attachRight(lastBranch, a);
        }
    }

public:
    explicit AssignmentMenu(string file = "assignment_data.csv")
        : Menu("Lab 6 - Binary Tree Grade Book"), dataFile(move(file)) {}

    void loadData() {
        records.clear();
        ifstream fin(dataFile);
        if (!fin.is_open()) {
            records.emplace_back("P1", "Participation", "Week 1 Discussion", "08/28/2023", "09/03/2023", 10, 10);
            records.emplace_back("Q1", "Quizzes", "Quiz 1", "09/10/2023", "09/10/2023", 20, 18);
            records.emplace_back("L1", "Labs", "Lab 1 Account", "09/15/2023", "09/22/2023", 100, 95);
            records.emplace_back("M1", "Midterm", "Midterm Exam", "10/20/2023", "10/20/2023", 100, 88);
            records.emplace_back("F1", "Final Exam", "Final Exam", "12/15/2023", "12/15/2023", 100, 92);
        } else {
            string line;
            while (getline(fin, line)) {
                if (line.empty()) continue;
                istringstream ss(line);
                string f[7];
                for (int i = 0; i < 7; ++i) getline(ss, f[i], ',');
                records.emplace_back(f[0], f[1], f[2], f[3], f[4], stod(f[5]), stod(f[6]));
            }
            fin.close();
        }
        rebuildTree();
    }

    void doList() const {
        cout << "\n--- Course Tree Hierarchy ---\n";
        tree.traversePreOrder([](const Assignment& a, int depth) {
            cout << string(depth * 2, ' ') << "|- [" << a.getGroupId() << "] "
                 << left << setw(22) << a.getName()
                 << fixed << setprecision(1)
                 << a.getPoints() << " / " << a.getPossiblePoints() << "\n";
        });
    }

    void doAdd() {
        string id, grp, name;
        double poss, pts;
        cout << "ID Group(Participation/Quizzes/Labs/Midterm/Final Exam) Possible Earned: ";
        cin >> id >> grp >> poss >> pts;
        cin.ignore();
        cout << "Assignment Name: "; getline(cin, name);
        records.emplace_back(id, grp, name, "", "", poss, pts);
        rebuildTree();
    }

    void doEdit() {
        string id;
        double newPts;
        cout << "Assignment ID to edit: "; cin >> id;
        for (auto& a : records) {
            if (a.getId() == id) {
                cout << "New Earned Points: "; cin >> newPts;
                a.setPoints(newPts);
                rebuildTree();
                cout << "Updated.\n";
                return;
            }
        }
        cout << "ID not found.\n";
    }

    void calculateGrade() const {
        map<string, double> earned, possible;
        tree.traversePreOrder([&](const Assignment& a, int) {
            if (groupWeights.count(a.getGroupId())) {
                earned[a.getGroupId()] += a.getPoints();
                possible[a.getGroupId()] += a.getPossiblePoints();
            }
        });

        double weightedTotal = 0.0;
        cout << "\n--- Weighted Grade Report ---\n"
             << left << setw(18) << "Category"
             << setw(10) << "Weight"
             << setw(12) << "Score (%)" << "\n"
             << string(40, '-') << "\n";

        for (const auto& [cat, weight] : groupWeights) {
            double score = (possible[cat] > 0) ? (earned[cat] / possible[cat]) * 100.0 : 0.0;
            weightedTotal += score * weight;
            cout << left << setw(18) << cat
                 << setw(10) << (to_string(static_cast<int>(weight)) + "%")
                 << fixed << setprecision(2) << score << "%\n";
        }

        double finalPct = weightedTotal / 100.0;
        char letter = (finalPct >= 90) ? 'A' : (finalPct >= 80) ? 'B' :
                      (finalPct >= 70) ? 'C' : (finalPct >= 60) ? 'D' : 'F';
        cout << string(40, '-') << "\n"
             << "Final Grade: " << fixed << setprecision(2)
             << finalPct << "% (" << letter << ")\n";
    }

    void doSave() const {
        ofstream fout("assignments.csv");
        for (const auto& a : records) fout << a.toCSV() << "\n";
        fout.close();
        cout << "Exported to assignments.csv.\n";
    }

    void displayMenu() const override {
        cout << "\n=== " << title << " ===\n"
             << "1. List Tree Hierarchy (doList)\n"
             << "2. Add Assignment (doAdd)\n"
             << "3. Edit Assignment (doEdit)\n"
             << "4. Calculate Weighted Grade\n"
             << "x. Exit & Save (doSave)\n"
             << "Choice: ";
    }

    void run() override {
        loadData();
        char choice;
        do {
            displayMenu();
            cin >> choice;
            switch (choice) {
                case '1': doList(); break;
                case '2': doAdd(); break;
                case '3': doEdit(); break;
                case '4': calculateGrade(); break;
                case 'x': case 'X': doSave(); break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 'x' && choice != 'X');
    }
};

#endif