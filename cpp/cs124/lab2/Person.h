#ifndef PERSON_H
#define PERSON_H

#include <string>

using namespace std;

class Person {
protected:
    string first_name;
    string middle_name;
    string last_name;

public:
    Person(string f = "", string m = "", string l = "")
        : first_name(move(f)), middle_name(move(m)), last_name(move(l)) {}
    virtual ~Person() = default;

    void setFirstName(const string& f) { first_name = f; }
    void setMiddleName(const string& m) { middle_name = m; }
    void setLastName(const string& l) { last_name = l; }

    string getFirstName() const { return first_name; }
    string getMiddleName() const { return middle_name; }
    string getLastName() const { return last_name; }
    string getFullName() const {
        return first_name + (middle_name.empty() ? "" : " " + middle_name) + " " + last_name;
    }
};

#endif