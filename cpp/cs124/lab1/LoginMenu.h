#ifndef LOGIN_MENU_H
#define LOGIN_MENU_H

#include "Menu.h"
#include "Login.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

class LoginMenu : public Menu {
private:
    vector<Login> users;
    string filename;
    int activeUserIndex = -1;

public:
    explicit LoginMenu(string file = "users_data.csv")
        : Menu("Lab 1 - User Account Management"), filename(move(file)) {}

    void loadData() {
        users.clear();
        ifstream fin(filename);
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            istringstream ss(line);
            string idStr, user, pass, inStr, outStr;
            getline(ss, idStr, ',');
            getline(ss, user, ',');
            getline(ss, pass, ',');
            getline(ss, inStr, ',');
            getline(ss, outStr, ',');
            users.emplace_back(stoi(idStr), user, pass,
                               DateTime::fromCSVString(inStr),
                               DateTime::fromCSVString(outStr));
        }
        fin.close();
    }

    void logout() {
        if (activeUserIndex >= 0 && activeUserIndex < static_cast<int>(users.size())) {
            users[activeUserIndex].setLogoutDateTime(DateTime::now());
        }
        ofstream fout(filename);
        for (const auto& u : users) {
            fout << u.toCSV() << "\n";
        }
        fout.close();
        cout << "Data saved to " << filename << ". Logged out.\n";
    }

    void displayMenu() const override {
        cout << "\n=== " << title << " ===\n"
             << "1. Login\n"
             << "2. Create Account\n"
             << "3. Remove Account\n"
             << "4. Reset Password\n"
             << "x. Exit & Save\n"
             << "Choice: ";
    }

    void doLogin() {
        string user, pass;
        for (int attempt = 1; attempt <= 3; ++attempt) {
            cout << "Username: "; cin >> user;
            cout << "Password: "; cin >> pass;
            for (size_t i = 0; i < users.size(); ++i) {
                if (users[i].getUsername() == user && users[i].getPassword() == pass) {
                    users[i].setLoginDateTime(DateTime::now());
                    activeUserIndex = static_cast<int>(i);
                    cout << "Login successful at "
                         << users[i].getLoginDateTime().toDisplayString() << "!\n";
                    return;
                }
            }
            cout << "Invalid credentials (" << attempt << "/3).\n";
        }
        cout << "Maximum login attempts exceeded.\n";
    }

    void doCreateAccount() {
        string user, pass;
        int id = users.empty() ? 1 : users.back().getUserId() + 1;
        cout << "New Username: "; cin >> user;
        cout << "New Password: "; cin >> pass;
        users.emplace_back(id, user, pass, DateTime::now(), DateTime::now());
        cout << "Account created (ID: " << id << ").\n";
    }

    void doRemoveAccount() {
        string user;
        cout << "Username to remove: "; cin >> user;
        auto it = remove_if(users.begin(), users.end(),
                            [&](const Login& l) { return l.getUsername() == user; });
        if (it != users.end()) {
            users.erase(it, users.end());
            cout << "Account removed.\n";
        } else {
            cout << "User not found.\n";
        }
    }

    void doResetPassword() {
        string user, newPass;
        cout << "Username: "; cin >> user;
        for (auto& u : users) {
            if (u.getUsername() == user) {
                cout << "New Password: "; cin >> newPass;
                u.setPassword(newPass);
                cout << "Password updated.\n";
                return;
            }
        }
        cout << "User not found.\n";
    }

    void run() override {
        loadData();
        char choice;
        do {
            displayMenu();
            cin >> choice;
            switch (choice) {
                case '1': doLogin(); break;
                case '2': doCreateAccount(); break;
                case '3': doRemoveAccount(); break;
                case '4': doResetPassword(); break;
                case 'x': case 'X': logout(); break;
                default: cout << "Invalid choice.\n";
            }
        } while (choice != 'x' && choice != 'X');
    }
};

#endif