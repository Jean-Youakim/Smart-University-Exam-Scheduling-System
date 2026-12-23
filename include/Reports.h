#ifndef REPORTS_H
#define REPORTS_H

#include <string>
#include <vector>

#include "Database.h"
#include "Scheduler.h"
#include "Timetable.h"

using namespace std;

// Each function builds a plain-text report. The console prints it and the GUI shows it
// in a text box, so both user interfaces display exactly the same results.

string conflictReport(const Database& database, const Scheduler& scheduler);

string timetableReport(const Database& database, const Timetable& timetable);

// Runs the greedy algorithm with several orderings and shows how many time slots each one needs.
string orderingComparisonReport(const Scheduler& scheduler, const vector<string>& customOrder);

// Compares a generated timetable with the real dates/times entered for the exams.
string actualScheduleReport(const Database& database, const Timetable& timetable);

#endif
