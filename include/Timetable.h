#ifndef TIMETABLE_H
#define TIMETABLE_H

#include <map>
#include <string>
#include <vector>

using namespace std;

// The result of one scheduling run.
struct Timetable {
    string orderingName;                  // which exam ordering was used
    vector<string> groupStudentIds;  // empty = all students were considered
    vector<string> processingOrder;  // exam IDs in the order the algorithm visited them
    map<string, int> examSlots;      // exam ID -> time slot number (1, 2, 3, ...)
    int slotCount = 0;                         // total number of time slots required

    bool isEmpty() const { return examSlots.empty(); }
};

#endif
