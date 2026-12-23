#include "Reports.h"

#include <algorithm>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>

#include "Utils.h"

using namespace std;

// "E1 (CS101 Programming I)"
static string examLabel(const Database& database, const string& examId)
{
    const Exam* exam = database.findExam(examId);
    if (exam == nullptr) {
        return examId;
    }
    const Course* course = database.findCourse(exam->getCourseCode());
    string courseName = (course != nullptr) ? " " + course->getName() : "";
    return examId + " (" + exam->getCourseCode() + courseName + ")";
}

// "S1 (Alice)"
static string studentLabel(const Database& database, const string& studentId)
{
    const Student* student = database.findStudent(studentId);
    if (student == nullptr) {
        return studentId;
    }
    return studentId + " (" + student->getName() + ")";
}

static bool studentTakesExam(const Database& database, const string& studentId, const string& examId)
{
    const Exam* exam = database.findExam(examId);
    if (exam == nullptr) {
        return false;
    }
    const Course* course = database.findCourse(exam->getCourseCode());
    return course != nullptr && course->hasStudent(studentId);
}

static string scopeLine(const Database& database, const vector<string>& groupStudentIds)
{
    if (groupStudentIds.empty()) {
        return "Scope: all students\n";
    }
    vector<string> labels;
    for (const string& studentId : groupStudentIds) {
        labels.push_back(studentLabel(database, studentId));
    }
    return "Scope: group members " + joinList(labels) + "\n";
}

// Draws a text table with borders, every column as wide as its longest value:
// +------+--------+
// | Exam | Course |
// +------+--------+
// | E1   | COE423 |
// +------+--------+
// Columns listed in rightAligned are aligned to the right (used for numbers).
static string textTable(const vector<string>& headers, const vector<vector<string>>& rows,
                        const set<size_t>& rightAligned = {})
{
    vector<size_t> widths;
    for (const string& header : headers) {
        widths.push_back(header.size());
    }
    for (const vector<string>& row : rows) {
        for (size_t column = 0; column < row.size() && column < widths.size(); column++) {
            widths[column] = max(widths[column], row[column].size());
        }
    }

    string border = "+";
    for (size_t width : widths) {
        border += string(width + 2, '-') + "+";
    }
    border += "\n";

    auto line = [&](const vector<string>& values) {
        string result = "|";
        for (size_t column = 0; column < widths.size(); column++) {
            string value = column < values.size() ? values[column] : "";
            string padding(widths[column] - value.size(), ' ');
            result += " " + (rightAligned.count(column) > 0 ? padding + value : value + padding) + " |";
        }
        return result + "\n";
    };

    string table = border + line(headers) + border;
    for (const vector<string>& row : rows) {
        table += line(row);
    }
    return table + border;
}

static string courseCodeOfExam(const Database& database, const string& examId)
{
    const Exam* exam = database.findExam(examId);
    return exam != nullptr ? exam->getCourseCode() : "?";
}

static string courseNameOfExam(const Database& database, const string& examId)
{
    const Course* course = database.findCourse(courseCodeOfExam(database, examId));
    return course != nullptr ? course->getName() : "?";
}

static string studentName(const Database& database, const string& studentId)
{
    const Student* student = database.findStudent(studentId);
    return student != nullptr ? student->getName() : studentId;
}

string conflictReport(const Database& database, const Scheduler& scheduler)
{
    ostringstream report;
    const vector<string>& examIds = scheduler.getExamIds();
    const vector<Conflict>& conflicts = scheduler.getConflicts();
    const Graph& graph = scheduler.getGraph();

    report << "===== Conflict Report =====\n";
    report << scopeLine(database, scheduler.getGroupStudentIds());
    report << "Exams considered: " << examIds.size() << "    Conflicts found: " << conflicts.size() << "\n\n";

    if (examIds.empty()) {
        report << "There are no exams to check.\n";
        return report.str();
    }

    // ---- 1. Conflict matrix: one row and one column per exam, the cell = number of shared students.
    map<pair<string, string>, size_t> sharedCount;
    for (const Conflict& conflict : conflicts) {
        sharedCount[{conflict.firstExamId, conflict.secondExamId}] = conflict.sharedStudentIds.size();
        sharedCount[{conflict.secondExamId, conflict.firstExamId}] = conflict.sharedStudentIds.size();
    }

    vector<string> matrixHeaders = {"Exam"};
    set<size_t> matrixNumberColumns;
    for (size_t column = 0; column < examIds.size(); column++) {
        matrixHeaders.push_back(examIds[column]);
        matrixNumberColumns.insert(column + 1);
    }
    vector<vector<string>> matrixRows;
    for (const string& rowExam : examIds) {
        vector<string> row = {rowExam + " " + courseCodeOfExam(database, rowExam)};
        for (const string& columnExam : examIds) {
            if (rowExam == columnExam) {
                row.push_back("-");
            } else {
                auto found = sharedCount.find({rowExam, columnExam});
                row.push_back(found != sharedCount.end() ? to_string(found->second) : ".");
            }
        }
        matrixRows.push_back(row);
    }
    report << "1. Conflict matrix (number of shared students, . = no conflict)\n";
    report << textTable(matrixHeaders, matrixRows, matrixNumberColumns) << "\n";

    // ---- 2. Every conflicting pair and the students who cause it.
    report << "2. Conflicting exam pairs (these exams can never be in the same time slot)\n";
    if (conflicts.empty()) {
        report << "No conflicts: all exams could take place at the same time.\n\n";
    } else {
        vector<vector<string>> pairRows;
        for (size_t number = 0; number < conflicts.size(); number++) {
            const Conflict& conflict = conflicts[number];
            vector<string> names;
            for (const string& studentId : conflict.sharedStudentIds) {
                names.push_back(studentName(database, studentId));
            }
            pairRows.push_back({to_string(number + 1),
                                conflict.firstExamId + " " + courseCodeOfExam(database, conflict.firstExamId),
                                conflict.secondExamId + " " + courseCodeOfExam(database, conflict.secondExamId),
                                to_string(conflict.sharedStudentIds.size()), joinList(names)});
        }
        report << textTable({"#", "Exam", "Exam", "Shared", "Shared students"}, pairRows, {0, 3}) << "\n";
    }

    // ---- 3. Per exam: which exams it conflicts with and its degree (used by "Largest degree first").
    vector<vector<string>> degreeRows;
    for (size_t vertex = 0; vertex < examIds.size(); vertex++) {
        vector<string> neighbors;
        for (int neighbor : graph.getNeighbors(static_cast<int>(vertex))) {
            neighbors.push_back(examIds[neighbor]);
        }
        sort(neighbors.begin(), neighbors.end());
        degreeRows.push_back({examIds[vertex], courseCodeOfExam(database, examIds[vertex]),
                              courseNameOfExam(database, examIds[vertex]),
                              neighbors.empty() ? "-" : joinList(neighbors),
                              to_string(graph.getDegree(static_cast<int>(vertex)))});
    }
    report << "3. Conflicts per exam (degree = number of conflicting exams)\n";
    report << textTable({"Exam", "Course", "Course name", "Conflicts with", "Degree"}, degreeRows, {4});
    return report.str();
}

string timetableReport(const Database& database, const Timetable& timetable)
{
    if (timetable.isEmpty()) {
        return "No timetable has been generated yet (or the data changed since the last one).\n";
    }

    ostringstream report;
    report << "===== Examination Timetable =====\n";
    report << scopeLine(database, timetable.groupStudentIds);
    report << "Ordering used: " << timetable.orderingName << "\n";
    report << "Processing order: " << joinList(timetable.processingOrder, " -> ") << "\n";
    report << "Total number of time slots required: " << timetable.slotCount << "\n\n";

    for (int slot = 1; slot <= timetable.slotCount; slot++) {
        report << "Time slot " << slot << ":\n";
        for (const auto& entry : timetable.examSlots) {
            if (entry.second == slot) {
                report << "    " << examLabel(database, entry.first) << "\n";
            }
        }
    }

    // Personal component: show each group member only the exams they take.
    if (!timetable.groupStudentIds.empty()) {
        report << "\nPersonal timetables of the group members:\n";
        for (const string& studentId : timetable.groupStudentIds) {
            report << "  " << studentLabel(database, studentId) << ":\n";
            for (int slot = 1; slot <= timetable.slotCount; slot++) {
                for (const auto& entry : timetable.examSlots) {
                    if (entry.second == slot && studentTakesExam(database, studentId, entry.first)) {
                        report << "      Time slot " << slot << ": " << examLabel(database, entry.first) << "\n";
                    }
                }
            }
        }
    }
    return report.str();
}

string orderingComparisonReport(const Scheduler& scheduler, const vector<string>& customOrder)
{
    const int RANDOM_RUNS = 5;

    vector<Timetable> results;
    results.push_back(scheduler.createTimetable(Ordering::InputOrder));
    results.push_back(scheduler.createTimetable(Ordering::LargestDegreeFirst));
    if (!customOrder.empty()) {
        results.push_back(scheduler.createTimetable(Ordering::Custom, customOrder));
    }
    for (int run = 1; run <= RANDOM_RUNS; run++) {
        Timetable randomResult = scheduler.createTimetable(Ordering::Random);
        randomResult.orderingName += " #" + to_string(run);
        results.push_back(randomResult);
    }

    ostringstream report;
    report << "===== Comparing Exam Orderings =====\n";
    report << "The greedy algorithm is run once per ordering on the same conflict graph.\n\n";
    report << left << setw(24) << "Ordering" << setw(8) << "Slots" << "Processing order\n";

    int fewestSlots = results[0].slotCount;
    int mostSlots = results[0].slotCount;
    for (const Timetable& result : results) {
        report << left << setw(24) << result.orderingName << setw(8) << result.slotCount
               << joinList(result.processingOrder, " -> ") << "\n";
        fewestSlots = min(fewestSlots, result.slotCount);
        mostSlots = max(mostSlots, result.slotCount);
    }

    report << "\nFewest time slots: " << fewestSlots << "    Most time slots: " << mostSlots << "\n";
    if (fewestSlots == mostSlots) {
        report << "For this data every tested ordering needs the same number of time slots.\n";
    } else {
        report << "The ordering changes the result: greedy coloring does not always find the minimum.\n";
    }
    return report.str();
}

string actualScheduleReport(const Database& database, const Timetable& timetable)
{
    if (timetable.isEmpty()) {
        return "Generate a timetable first, then compare it with the actual schedule.\n";
    }

    ostringstream report;
    report << "===== Generated Timetable vs. University's Actual Schedule =====\n";
    report << scopeLine(database, timetable.groupStudentIds) << "\n";
    report << left << setw(12) << "Exam" << setw(12) << "Course"
           << setw(18) << "Generated slot" << "Actual date/time\n";

    set<string> distinctActualTimes;
    vector<string> examsWithoutActualTime;
    for (const string& examId : timetable.processingOrder) {
        const Exam* exam = database.findExam(examId);
        if (exam == nullptr) {
            continue;
        }
        string actualTime = exam->getActualTime();
        if (actualTime.empty()) {
            examsWithoutActualTime.push_back(examId);
        } else {
            distinctActualTimes.insert(actualTime);
        }
        report << left << setw(12) << examId << setw(12) << exam->getCourseCode()
               << setw(18) << ("Slot " + to_string(timetable.examSlots.at(examId)))
               << (actualTime.empty() ? "(not entered)" : actualTime) << "\n";
    }

    report << "\nGenerated timetable: " << timetable.slotCount << " time slots.\n";
    report << "Actual schedule:     " << distinctActualTimes.size() << " different dates/times";
    if (!examsWithoutActualTime.empty()) {
        report << " (exams without an actual time are ignored: " << joinList(examsWithoutActualTime) << ")";
    }
    report << ".\n";

    // A conflict in the real schedule = two conflicting exams placed at exactly the same date/time.
    Scheduler scheduler(database, timetable.groupStudentIds);
    report << "\nConflicts in the actual schedule (exams sharing students at the same date/time):\n";
    int actualClashes = 0;
    for (const Conflict& conflict : scheduler.getConflicts()) {
        string firstTime = database.findExam(conflict.firstExamId)->getActualTime();
        string secondTime = database.findExam(conflict.secondExamId)->getActualTime();
        if (!firstTime.empty() && firstTime == secondTime) {
            vector<string> sharedLabels;
            for (const string& studentId : conflict.sharedStudentIds) {
                sharedLabels.push_back(studentLabel(database, studentId));
            }
            report << "    " << conflict.firstExamId << " and " << conflict.secondExamId << " at " << firstTime
                   << " (shared: " << joinList(sharedLabels) << ")\n";
            actualClashes++;
        }
    }
    if (actualClashes == 0) {
        report << "    none\n";
    }
    report << "Conflicts in the generated timetable: none (greedy coloring never gives connected exams the same slot).\n";
    return report.str();
}
