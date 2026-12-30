#ifndef CONTACT_H
#define CONTACT_H

#include "Person.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

class Contact : public Person {
private:
    int id;
    string role, organization, address, city, county, state, zip, phone1, phone2, email;

public:
    Contact(int id = 0, string f = "", string m = "", string l = "",
            string r = "", string org = "", string addr = "",
            string c = "", string cnty = "", string st = "",
            string z = "", string p1 = "", string p2 = "", string em = "")
        : Person(move(f), move(m), move(l)),
          id(id), role(move(r)), organization(move(org)), address(move(addr)),
          city(move(c)), county(move(cnty)), state(move(st)),
          zip(move(z)), phone1(move(p1)), phone2(move(p2)), email(move(em)) {}

    int getId() const { return id; }
    void setId(int i) { id = i; }
    string getRole() const { return role; }
    string getOrganization() const { return organization; }
    string getAddress() const { return address; }
    string getCity() const { return city; }
    string getCounty() const { return county; }
    string getState() const { return state; }
    string getZip() const { return zip; }
    string getPhone1() const { return phone1; }
    string getPhone2() const { return phone2; }
    string getEmail() const { return email; }

    void setRole(const string& v) { role = v; }
    void setOrganization(const string& v) { organization = v; }
    void setEmail(const string& v) { email = v; }
    void setPhone1(const string& v) { phone1 = v; }

    bool operator<(const Contact& o) const {
        if (last_name != o.last_name) return last_name < o.last_name;
        return first_name < o.first_name;
    }
    bool operator>(const Contact& o) const {
        if (last_name != o.last_name) return last_name > o.last_name;
        return first_name > o.first_name;
    }
    bool operator==(const Contact& o) const { return id == o.id; }

    string toCSV() const {
        return to_string(id) + "," + first_name + "," + middle_name + "," + last_name + "," +
               role + "," + organization + "," + address + "," + city + "," + county + "," +
               state + "," + zip + "," + phone1 + "," + phone2 + "," + email;
    }

    static Contact fromCSV(const string& line) {
        istringstream ss(line);
        string f[14];
        for (int i = 0; i < 14; ++i) getline(ss, f[i], ',');
        return Contact(stoi(f[0].empty() ? "0" : f[0]), f[1], f[2], f[3], f[4],
                       f[5], f[6], f[7], f[8], f[9], f[10], f[11], f[12], f[13]);
    }

    friend ostream& operator<<(ostream& os, const Contact& c) {
        os << left << setw(5) << c.id
           << setw(22) << c.getFullName()
           << setw(14) << c.role
           << setw(24) << c.email
           << setw(15) << c.phone1;
        return os;
    }
};

#endif