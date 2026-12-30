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