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