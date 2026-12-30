# CS-124 Data Structures — Complete Lab Suite Documentation & C++17 Solution

## Course Overview
This grade book and management suite features a progressive series of lab assignments developed by **Dr. Jim Pham** for **Ohlone College's CS-124 Data Structures** course. Each lab builds directly upon the previous one, transitioning from basic object-oriented inheritance and operator overloading to custom generic arrays, doubly linked lists, hash tables, exception handling, and binary trees.

| Lab | Title | Core Data Structure / Concept | Persistence File |
| :--- | :--- | :--- | :--- |
| **Lab 1** | User Account Management System | Two-tier inheritance (`Time` $\rightarrow$ `DateTime`), operator overloading, `vector<Login>` | `users_data.csv` |
| **Lab 2** | Student Contact Management System | Custom generic `ArrayListType<T>`, Selection Sort, pointer-based controller | `contact_data.csv` |
| **Lab 3 & 4** | User Discussions Management System | Generic `DoublyLinkedList<T>`, Iterator, recursive QuickSort, mid-point Binary Search | `discussions.dat` |
| **Lab 5** | Enhanced Discussions System | Custom `HashTable<V>` ($O(1)$ lookup), `map`, `try`/`catch` custom exceptions | `discussions.dat` |
| **Lab 6** | Weighted Grade Book Application | Generic `BinaryTree<T>`, pre-order traversal, weighted grade calculation | `assignments.csv` |

---

## Lab 1: User Account Management System

### Description
A persistent, object-oriented C++ application that manages user credentials and tracks login/logout timestamps using a custom class hierarchy and relational operator overloading. The application runs continuously until the user selects the exit option.

### Requirements
* **Data Hierarchy:**
  * Base class `Time` with private/protected members `hour`, `minute`, `second`, full getters/setters, parameterized constructor, and virtual destructor.
  * Derived class `DateTime` (publicly inherits from `Time`) adding `month`, `day`, `year`, supporting display format `Sun 02/25/2026` and CSV format `dd/mm/yyyy hh:mm:ss`.
* **User Account Logic (`Login`):**
  * Members: `userId`, `username`, `password`, `loginDateTime`, `logoutDateTime`.
  * Overload all six relational operators (`==`, `!=`, `>`, `<`, `>=`, `<=`) comparing `Login` objects by `loginDateTime`.
* **Controller & Interface (`Menu` / `LoginMenu`):**
  * Manage accounts in memory using `vector<Login> users`.
  * Provide Login (3 retries), Create Account, Remove Account, Reset Password, and Exit (`x`) triggering `logout()` to save back to `users_data.csv`.
* **Submission:** `lab1-YourName.zip` containing all `.h`/`.cpp` files, `users_data.csv`, and running screenshots.

### `DateTime.h`
```cpp
#ifndef DATETIME_H
#define DATETIME_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>
#include <tuple>

using namespace std;

class Time {
protected:
    int hour;
    int minute;
    int second;

public:
    Time(int h = 0, int m = 0, int s = 0) : hour(h), minute(m), second(s) {}
    virtual ~Time() = default;

    void setHour(int h) { hour = h; }
    void setMinute(int m) { minute = m; }
    void setSecond(int s) { second = s; }

    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }
};

class DateTime : public Time {
private:
    int month;
    int day;
    int year;

    string getDayOfWeek() const {
        tm time_in = {};
        time_in.tm_year = year - 1900;
        time_in.tm_mon = month - 1;
        time_in.tm_mday = day;
        mktime(&time_in);
        const char* days[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };
        return (time_in.tm_wday >= 0 && time_in.tm_wday < 7) ? days[time_in.tm_wday] : "Day";
    }

public:
    DateTime(int m = 1, int d = 1, int y = 2026, int h = 0, int min = 0, int s = 0)
        : Time(h, min, s), month(m), day(d), year(y) {}
    ~DateTime() override = default;

    static DateTime now() {
        time_t t = time(nullptr);
        tm* lt = localtime(&t);
        return DateTime(lt->tm_mon + 1, lt->tm_mday, lt->tm_year + 1900,
                        lt->tm_hour, lt->tm_min, lt->tm_sec);
    }

    void setMonth(int m) { month = m; }
    void setDay(int d) { day = d; }
    void setYear(int y) { year = y; }

    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getYear() const { return year; }

    // Format: Sun 02/25/2026
    string toDisplayString() const {
        ostringstream oss;
        oss << getDayOfWeek() << " "
            << setfill('0') << setw(2) << month << "/"
            << setfill('0') << setw(2) << day << "/"
            << setw(4) << year;
        return oss.str();
    }

    // CSV format: dd/mm/yyyy hh:mm:ss
    string toCSVString() const {
        ostringstream oss;
        oss << setfill('0') << setw(2) << day << "/"
            << setfill('0') << setw(2) << month << "/"
            << setw(4) << year << " "
            << setfill('0') << setw(2) << hour << ":"
            << setfill('0') << setw(2) << minute << ":"
            << setfill('0') << setw(2) << second;
        return oss.str();
    }

    static DateTime fromCSVString(const string& str) {
        int d = 1, m = 1, y = 2026, h = 0, min = 0, s = 0;
        char sep;
        istringstream iss(str);
        iss >> d >> sep >> m >> sep >> y >> h >> sep >> min >> sep >> s;
        return DateTime(m, d, y, h, min, s);
    }

    auto asTuple() const { return tie(year, month, day, hour, minute, second); }
    bool operator==(const DateTime& o) const { return asTuple() == o.asTuple(); }
    bool operator!=(const DateTime& o) const { return asTuple() != o.asTuple(); }
    bool operator<(const DateTime& o)  const { return asTuple() < o.asTuple(); }
    bool operator>(const DateTime& o)  const { return asTuple() > o.asTuple(); }
    bool operator<=(const DateTime& o) const { return asTuple() <= o.asTuple(); }
    bool operator>=(const DateTime& o) const { return asTuple() >= o.asTuple(); }
};

#endif
```

### `Login.h`
```cpp
#ifndef LOGIN_H
#define LOGIN_H

#include "DateTime.h"
#include <string>

using namespace std;

class Login {
private:
    int userId;
    string username;
    string password;
    DateTime loginDateTime;
    DateTime logoutDateTime;

public:
    Login(int id = 0, string user = "", string pass = "",
          DateTime inTime = DateTime(), DateTime outTime = DateTime())
        : userId(id), username(move(user)), password(move(pass)),
          loginDateTime(inTime), logoutDateTime(outTime) {}

    int getUserId() const { return userId; }
    string getUsername() const { return username; }
    string getPassword() const { return password; }
    DateTime getLoginDateTime() const { return loginDateTime; }
    DateTime getLogoutDateTime() const { return logoutDateTime; }

    void setUserId(int id) { userId = id; }
    void setUsername(const string& u) { username = u; }
    void setPassword(const string& p) { password = p; }
    void setLoginDateTime(const DateTime& dt) { loginDateTime = dt; }
    void setLogoutDateTime(const DateTime& dt) { logoutDateTime = dt; }

    bool operator==(const Login& o) const { return loginDateTime == o.loginDateTime; }
    bool operator!=(const Login& o) const { return loginDateTime != o.loginDateTime; }
    bool operator>(const Login& o)  const { return loginDateTime > o.loginDateTime; }
    bool operator<(const Login& o)  const { return loginDateTime < o.loginDateTime; }
    bool operator>=(const Login& o) const { return loginDateTime >= o.loginDateTime; }
    bool operator<=(const Login& o) const { return loginDateTime <= o.loginDateTime; }

    string toCSV() const {
        return to_string(userId) + "," + username + "," + password + "," +
               loginDateTime.toCSVString() + "," + logoutDateTime.toCSVString();
    }
};

#endif
```

### `Menu.h`
```cpp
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
```

### `LoginMenu.h`
```cpp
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
```

---

## Lab 2: Student Contact Management System

### Description
An OOP system extending Lab 1 to manage student contacts using a custom-built generic array list template (`ArrayListType<T>`) instead of `std::vector`, demonstrating core data structure operations (accessing, searching, inserting, deleting, and sorting).

### Requirements
* **Data Model (`Person` & `Contact`):**
  * `Person` stores `first_name`, `middle_name`, and `last_name`.
  * `Contact` inherits from `Person` and adds `id`, `role`, `organization`, `address`, `city`, `county`, `state`, `zip`, `phone1`, `phone2`, `email`, with getters/setters and `<` / `>` operators for sorting.
* **Data Structure (`ArrayListType<T>` & `ContactList`):**
  * Dynamic array pointer `T* list`, `length`, and `maxSize`.
  * Methods: `isEmpty()`, `isFull()`, `listSize()`, `maxListSize()`, `print()`, `isItemAtEqual()`, `insertAt()`, `insertEnd()`, `removeAt()`, `retrieveAt()`, `replaceAt()`, `clearList()`, and Selection Sort.
  * `ContactList` inherits from `ArrayListType<Contact>` and persists to `contact_data.csv`.
* **Controller (`ContactMenu`):**
  * Uses a pointer member `ContactList* pList` with proper `new` allocation and `delete` deallocation.
  * Formatted console tables using `<iomanip>` (`setw`, `left`, `right`) and `doSortBy()`.

### `Person.h`
```cpp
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
```

### `Contact.h`
```cpp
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
```

### `ArrayListType.h`
```cpp
#ifndef ARRAY_LIST_TYPE_H
#define ARRAY_LIST_TYPE_H

#include <iostream>
#include <functional>
#include <stdexcept>
#include <utility>

using namespace std;

template <typename T>
class ArrayListType {
protected:
    T* list;
    int length;
    int maxSize;

public:
    explicit ArrayListType(int size = 100) : length(0), maxSize(size) {
        if (size <= 0) maxSize = 100;
        list = new T[maxSize];
    }

    virtual ~ArrayListType() {
        delete[] list;
    }

    bool isEmpty() const { return length == 0; }
    bool isFull() const { return length == maxSize; }
    int listSize() const { return length; }
    int maxListSize() const { return maxSize; }

    void print() const {
        for (int i = 0; i < length; ++i)
            cout << list[i] << "\n";
    }

    bool isItemAtEqual(int location, const T& item) const {
        if (location < 0 || location >= length) return false;
        return list[location] == item;
    }

    void insertAt(int location, const T& item) {
        if (isFull() || location < 0 || location > length) {
            throw out_of_range("Cannot insert at specified location.");
        }
        for (int i = length; i > location; --i) {
            list[i] = list[i - 1];
        }
        list[location] = item;
        ++length;
    }

    void insertEnd(const T& item) {
        if (isFull()) throw overflow_error("List is full.");
        list[length++] = item;
    }

    void removeAt(int location) {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for removal.");
        }
        for (int i = location; i < length - 1; ++i) {
            list[i] = list[i + 1];
        }
        --length;
    }

    void retrieveAt(int location, T& retItem) const {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for retrieval.");
        }
        retItem = list[location];
    }

    void replaceAt(int location, const T& repItem) {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for replacement.");
        }
        list[location] = repItem;
    }

    void clearList() { length = 0; }

    void selectionSort(function<bool(const T&, const T&)> comp =
                       [](const T& a, const T& b) { return a < b; }) {
        for (int i = 0; i < length - 1; ++i) {
            int minIdx = i;
            for (int j = i + 1; j < length; ++j) {
                if (comp(list[j], list[minIdx])) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                swap(list[i], list[minIdx]);
            }
        }
    }
};

#endif
```

### `ContactList.h`
```cpp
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
```

### `ContactMenu.h`
```cpp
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
```

---

## Labs 3, 4 & 5: User Discussions (Doubly Linked List, QuickSort, Binary Search, Hash Table, `map` & Exceptions)

### Description
Transitions from contiguous array storage to a dynamic, node-based `DoublyLinkedList<T>` with bidirectional navigation (Labs 3 & 4), then adds resilient `try`/`catch` file I/O with a custom `DiscussionException`, a polynomial rolling `HashTable<V>` for $O(1)$ lookups, and `std::map` indexing (Lab 5).

### Requirements
* **Data Model (`Discussion`):** Inherits from `Person`, stores `subject`, `postDate` (`DateTime`), and `discussionText` (handles `\` line-continuation character for multi-line input), with `<`, `>`, `==`, `!=` operators.
* **Doubly Linked List (`DoublyLinkedList<T>`):** Node with `data`, `next`, `back`; nested `Iterator`; navigation methods `moveFirst()`, `moveLast()`, `moveNext()`, `movePrevious()`; recursive `quickSort` (ascending/descending by field); and mid-point `binarySearch`.
* **Exception Handling & Associative Structures (Lab 5):**
  * Custom `DiscussionException` wrapping file I/O with retry prompt on missing or corrupted `discussions.dat`.
  * Custom `HashTable<V>` using $h = \sum_{i=0}^{n-1} 31^{(n-1-i)} \cdot \text{str}[i]$ with chaining for collision handling.
  * `map<string, Discussion>` indexing and synchronization across all three layers (Linked List, Hash Table, and Map).

### `Discussion.h`
```cpp
#ifndef DISCUSSION_H
#define DISCUSSION_H

#include "Person.h"
#include "DateTime.h"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

class Discussion : public Person {
private:
    string subject;
    DateTime postDate;
    string discussionText;

public:
    Discussion(string f = "", string l = "", string subj = "",
               DateTime dt = DateTime::now(), string text = "")
        : Person(move(f), "", move(l)),
          subject(move(subj)), postDate(dt), discussionText(move(text)) {}

    string getSubject() const { return subject; }
    DateTime getPostDate() const { return postDate; }
    string getDiscussionText() const { return discussionText; }

    void setSubject(const string& s) { subject = s; }
    void setPostDate(const DateTime& dt) { postDate = dt; }
    void setDiscussionText(const string& t) { discussionText = t; }

    static string readMultilineInput() {
        string result, line;
        cout << "Enter text (end lines with '\\' to continue):\n";
        while (getline(cin, line)) {
            if (!line.empty() && line.back() == '\\') {
                line.pop_back();
                result += line + "\n";
            } else {
                result += line;
                break;
            }
        }
        return result;
    }

    bool operator<(const Discussion& o)  const { return subject < o.subject; }
    bool operator>(const Discussion& o)  const { return subject > o.subject; }
    bool operator==(const Discussion& o) const { return subject == o.subject; }
    bool operator!=(const Discussion& o) const { return subject != o.subject; }

    friend ostream& operator<<(ostream& os, const Discussion& d) {
        os << left << setw(25) << d.subject
           << setw(20) << d.getFullName()
           << setw(18) << d.postDate.toDisplayString();
        return os;
    }
};

#endif
```

### `DoublyLinkedList.h`
```cpp
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <functional>

using namespace std;

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node* back;
        explicit Node(const T& d) : data(d), next(nullptr), back(nullptr) {}
    };

    class Iterator {
    private:
        Node* current;
    public:
        explicit Iterator(Node* n = nullptr) : current(n) {}
        T& operator*() { return current->data; }
        Node* getNode() const { return current; }
        bool isValid() const { return current != nullptr; }
        Iterator& operator++() { if (current) current = current->next; return *this; }
        Iterator& operator--() { if (current) current = current->back; return *this; }
        bool operator!=(const Iterator& o) const { return current != o.current; }
    };

private:
    Node* head;
    Node* tail;
    Node* currentNav;
    int count;

    Node* partition(Node* low, Node* high, function<bool(const T&, const T&)> comp) {
        T pivot = high->data;
        Node* i = low->back;
        for (Node* j = low; j != high; j = j->next) {
            if (comp(j->data, pivot)) {
                i = (i == nullptr) ? low : i->next;
                swap(i->data, j->data);
            }
        }
        i = (i == nullptr) ? low : i->next;
        swap(i->data, high->data);
        return i;
    }

    void quickSortRec(Node* low, Node* high, function<bool(const T&, const T&)> comp) {
        if (high != nullptr && low != high && low != high->next) {
            Node* p = partition(low, high, comp);
            quickSortRec(low, p->back, comp);
            quickSortRec(p->next, high, comp);
        }
    }

    Node* getMiddle(Node* start, Node* last) const {
        if (start == nullptr) return nullptr;
        Node* slow = start;
        Node* fast = start->next;
        while (fast != last) {
            fast = fast->next;
            if (fast != last) {
                slow = slow->next;
                fast = fast->next;
            }
        }
        return slow;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), currentNav(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head = tail = currentNav = nullptr;
        count = 0;
    }

    int size() const { return count; }
    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }
    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    void insertEnd(const T& item) {
        Node* n = new Node(item);
        if (!head) {
            head = tail = currentNav = n;
        } else {
            tail->next = n;
            n->back = tail;
            tail = n;
        }
        ++count;
    }

    bool removeNode(Node* target) {
        if (!target) return false;
        if (target == head) head = target->next;
        if (target == tail) tail = target->back;
        if (target->next) target->next->back = target->back;
        if (target->back) target->back->next = target->next;
        if (currentNav == target) currentNav = head;
        delete target;
        --count;
        return true;
    }

    Node* moveFirst()    { currentNav = head; return currentNav; }
    Node* moveLast()     { currentNav = tail; return currentNav; }
    Node* moveNext()     { if (currentNav && currentNav->next) currentNav = currentNav->next; return currentNav; }
    Node* movePrevious() { if (currentNav && currentNav->back) currentNav = currentNav->back; return currentNav; }
    Node* getCurrent() const { return currentNav; }

    void quickSort(function<bool(const T&, const T&)> comp) {
        quickSortRec(head, tail, comp);
    }

    Node* binarySearch(const T& target,
                       function<bool(const T&, const T&)> eq,
                       function<bool(const T&, const T&)> lt) const {
        Node* start = head;
        Node* last = nullptr;
        do {
            Node* mid = getMiddle(start, last);
            if (!mid) return nullptr;
            if (eq(mid->data, target)) return mid;
            if (lt(mid->data, target)) start = mid->next;
            else last = mid;
        } while (last == nullptr || last != start);
        return nullptr;
    }
};

#endif
```

### `HashTable.h`
```cpp
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <vector>
#include <list>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

class DiscussionException : public runtime_error {
public:
    explicit DiscussionException(const string& msg) : runtime_error(msg) {}
};

template <typename V>
class HashTable {
private:
    static const size_t TABLE_SIZE = 101;
    vector<list<pair<string, V>>> table;

    size_t computeHash(const string& str) const {
        unsigned long long h = 0;
        for (char c : str) {
            h = h * 31 + static_cast<unsigned char>(c);
        }
        return static_cast<size_t>(h % TABLE_SIZE);
    }

public:
    HashTable() : table(TABLE_SIZE) {}

    void insert(const string& key, const V& value) {
        size_t idx = computeHash(key);
        for (auto& kv : table[idx]) {
            if (kv.first == key) {
                kv.second = value;
                return;
            }
        }
        table[idx].emplace_back(key, value);
    }

    V* find(const string& key) {
        size_t idx = computeHash(key);
        for (auto& kv : table[idx]) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }

    bool remove(const string& key) {
        size_t idx = computeHash(key);
        auto& bucket = table[idx];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (auto& bucket : table) bucket.clear();
    }
};

#endif
```

### `DiscussionMenu.h`
```cpp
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
```

---

## Lab 6: Grade Book App using Binary Tree

### Description
Uses a generic `BinaryTree<T>` template to represent a hierarchical course structure (`Fall 2023 CS-124-03` root, category branches, and assignment leaves) and calculates weighted final letter grades.

### Requirements
* **Weighted Grade Scale:** Class Participation (10%), Quizzes (10%), Labs (30%), Midterm (20%), Final Exam (30%).
* **Calculation Formula:**
  * Category Score $= (\frac{\text{Total Earned}}{\text{Total Possible}}) \times 100$
  * Weighted Total $= \sum (\text{Category Score} \times \text{Weight \%})$
  * Final Result $= \frac{\text{Weighted Total}}{100}$
* **Classes:** `Assignment` (`Id`, `GroupId`, `Name`, `StartDate`, `EndDate`, `PossiblePoints`, `Points`) and `AssignmentMenu` (`doList`, `doAdd`, `doEdit`, `calculateGrade`, `doSave`).
* **Formatting:** Aligned grade reports using `setw` and `fixed`.

### `BinaryTree.h`
```cpp
#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <iostream>
#include <functional>

using namespace std;

template <typename T>
class BinaryTree {
public:
    struct Node {
        T data;
        Node* left;
        Node* right;
        explicit Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };

private:
    Node* root;

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void preOrder(Node* n, function<void(const T&, int)> visit, int depth) const {
        if (!n) return;
        visit(n->data, depth);
        preOrder(n->left, visit, depth + 1);
        preOrder(n->right, visit, depth + 1);
    }

public:
    BinaryTree() : root(nullptr) {}
    ~BinaryTree() { destroy(root); }

    Node* getRoot() const { return root; }
    void setRoot(const T& data) {
        destroy(root);
        root = new Node(data);
    }

    Node* attachLeft(Node* parent, const T& data) {
        if (!parent) return nullptr;
        parent->left = new Node(data);
        return parent->left;
    }

    Node* attachRight(Node* parent, const T& data) {
        if (!parent) return nullptr;
        parent->right = new Node(data);
        return parent->right;
    }

    void traversePreOrder(function<void(const T&, int)> visit) const {
        preOrder(root, visit, 0);
    }
};

#endif
```

### `Assignment.h`
```cpp
#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H

#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

class Assignment {
private:
    string id;
    string groupId;
    string name;
    string startDate;
    string endDate;
    double possiblePoints;
    double points;

public:
    Assignment(string i = "", string g = "", string n = "",
               string sd = "", string ed = "", double poss = 0.0, double pts = 0.0)
        : id(move(i)), groupId(move(g)), name(move(n)),
          startDate(move(sd)), endDate(move(ed)),
          possiblePoints(poss), points(pts) {}

    string getId() const { return id; }
    string getGroupId() const { return groupId; }
    string getName() const { return name; }
    double getPossiblePoints() const { return possiblePoints; }
    double getPoints() const { return points; }

    void setPoints(double p) { points = p; }
    void setPossiblePoints(double p) { possiblePoints = p; }

    string toCSV() const {
        ostringstream oss;
        oss << id << "," << groupId << "," << name << ","
            << startDate << "," << endDate << ","
            << possiblePoints << "," << points;
        return oss.str();
    }
};

#endif
```

### `AssignmentMenu.h`
```cpp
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
```

---

## Main Driver (`main.cpp`)
```cpp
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
```

---

## Build & Run
Place all `.h` files and `main.cpp` in the same directory and compile with any C++17 compiler:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o cs124_labs
./cs124_labs
```

## Lab 5 Changelog Summary
Per the Lab 5 documentation requirement:
1. **Try-Catch Blocks:** Located in `DiscussionMenu::loadWithRetry()`, wrapping `ifstream` open and line-parsing logic to throw/catch `DiscussionException` on missing or corrupted files.
2. **$O(1)$ Hash Table Features:** Option 2 (`View Details`) and Option 4 (`Edit / Delete`) in `DiscussionMenu::run()` perform direct lookups via `hashTable` using $h = \sum_{i=0}^{n-1} 31^{(n-1-i)} \cdot \text{str}[i]$.
3. **Synchronization:** `syncStructuresFromList()` rebuilds `hashTable` and `subjectMap` after loading, and every add/delete updates `DoublyLinkedList`, `HashTable`, and `map` together so navigation and lookup remain aligned.