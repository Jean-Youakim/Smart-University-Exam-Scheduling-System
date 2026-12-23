#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <set>
#include <string>
#include <vector>

#include "Database.h"
#include "Graph.h"
#include "Timetable.h"

using namespace std;

// The order in which the greedy algorithm visits the exams.
enum class Ordering {
    InputOrder,          // the order in which the exams were created
    LargestDegreeFirst,  // exams with the most conflicts first
    Random,              // a random shuffle
    Custom               // an order typed in by the user
};

string orderingName(Ordering ordering);

// Two exams that cannot take place at the same time, and the students they share.
struct Conflict {
    string firstExamId;
    string secondExamId;
    vector<string> sharedStudentIds;
};

// Builds the conflict graph from the database and uses greedy coloring to create timetables.
//
// Vertex i of the graph is the exam examIds[i]. An edge connects two exams
// when their courses share at least one (considered) student.
class Scheduler {
public:
    // If groupMembers is empty, all students are considered (whole university).
    // Otherwise only those students are considered (the personal group timetable):
    // only exams taken by a group member are scheduled, and only shared group members create conflicts.
    Scheduler(const Database& database, const vector<string>& groupMembers = {});

    const vector<string>& getExamIds() const;
    const vector<string>& getGroupStudentIds() const;
    const vector<Conflict>& getConflicts() const;
    const Graph& getGraph() const;

    vector<int> createOrder(Ordering ordering, const vector<string>& customOrder = {}) const;
    Timetable createTimetable(Ordering ordering, const vector<string>& customOrder = {}) const;

private:
    vector<string> groupStudentIds;
    vector<string> examIds;
    vector<set<string>> examStudents;  // examStudents[i] = considered students of exam i
    vector<Conflict> conflicts;
    Graph graph;
};

#endif
