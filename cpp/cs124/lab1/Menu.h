#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <string>

using namespace std;

class Menu {
protected:
    string title;
public:
    explicit Menu(string t = "Main Menu") : title(move(t)) {}
    virtual ~Menu() = default;
    virtual void displayMenu() const = 0;
    virtual void run() = 0;
};

#endif