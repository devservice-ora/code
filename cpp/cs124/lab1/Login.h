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