#include "Scheduler.h"

#include <algorithm>
#include <random>
#include <stdexcept>

#include "Utils.h"

using namespace std;

string orderingName(Ordering ordering)
{
    switch (ordering) {
    case Ordering::InputOrder:
        return "Input order";
    case Ordering::LargestDegreeFirst:
        return "Largest degree first";
    case Ordering::Random:
        return "Random";
    case Ordering::Custom:
        return "Custom";
    }
    return "Unknown";
}

Scheduler::Scheduler(const Database& database, const vector<string>& groupMembers)
{
    set<string> groupSet;
    for (const string& rawId : groupMembers) {
        string studentId = trim(rawId);
        if (database.findStudent(studentId) == nullptr) {
            throw runtime_error("Group member " + studentId + " is not a known student.");
        }
        if (groupSet.count(studentId) == 0) {
            groupSet.insert(studentId);
            groupStudentIds.push_back(studentId);
        }
    }
    bool groupMode = !groupStudentIds.empty();

    // Step 1: every exam becomes a vertex (in group mode only exams taken by a group member).
    for (const Exam& exam : database.getExams()) {
        set<string> students;
        const Course* course = database.findCourse(exam.getCourseCode());
        if (course != nullptr) {
            for (const string& studentId : course->getStudentIds()) {
                if (!groupMode || groupSet.count(studentId) > 0) {
                    students.insert(studentId);
                }
            }
        }

        if (groupMode && students.empty()) {
            continue;
        }
        examIds.push_back(exam.getId());
        examStudents.push_back(students);
    }

    // Step 2: compare every pair of exams once; a shared student means a conflict (an edge).
    graph = Graph(static_cast<int>(examIds.size()));
    for (size_t first = 0; first < examIds.size(); first++) {
        for (size_t second = first + 1; second < examIds.size(); second++) {
            vector<string> shared;
            for (const string& studentId : examStudents[first]) {
                if (examStudents[second].count(studentId) > 0) {
                    shared.push_back(studentId);
                }
            }

            if (!shared.empty()) {
                graph.addEdge(static_cast<int>(first), static_cast<int>(second));
                conflicts.push_back({examIds[first], examIds[second], shared});
            }
        }
    }
}

const vector<string>& Scheduler::getExamIds() const
{
    return examIds;
}

const vector<string>& Scheduler::getGroupStudentIds() const
{
    return groupStudentIds;
}

const vector<Conflict>& Scheduler::getConflicts() const
{
    return conflicts;
}

const Graph& Scheduler::getGraph() const
{
    return graph;
}

vector<int> Scheduler::createOrder(Ordering ordering, const vector<string>& customOrder) const
{
    int examCount = static_cast<int>(examIds.size());
    vector<int> order;

    if (ordering == Ordering::InputOrder || ordering == Ordering::Random) {
        for (int vertex = 0; vertex < examCount; vertex++) {
            order.push_back(vertex);
        }
        if (ordering == Ordering::Random) {
            static mt19937 generator(random_device{}());
            shuffle(order.begin(), order.end(), generator);
        }
    } else if (ordering == Ordering::LargestDegreeFirst) {
        // Go from the highest possible degree down to 0, so exams with more conflicts come first.
        // Exams with the same degree keep their input order.
        for (int degree = examCount - 1; degree >= 0; degree--) {
            for (int vertex = 0; vertex < examCount; vertex++) {
                if (graph.getDegree(vertex) == degree) {
                    order.push_back(vertex);
                }
            }
        }
    } else {
        // Custom order: every scheduled exam must appear exactly once.
        vector<bool> alreadyUsed(examCount, false);
        for (const string& examId : customOrder) {
            auto position = find(examIds.begin(), examIds.end(), examId);
            if (position == examIds.end()) {
                throw runtime_error("Exam " + examId + " in the custom order is not one of the exams being scheduled.");
            }
            int vertex = static_cast<int>(position - examIds.begin());
            if (alreadyUsed[vertex]) {
                throw runtime_error("Exam " + examId + " appears more than once in the custom order.");
            }
            alreadyUsed[vertex] = true;
            order.push_back(vertex);
        }
        if (static_cast<int>(order.size()) != examCount) {
            throw runtime_error("The custom order must contain all " + to_string(examCount) +
                                     " exams being scheduled: " + joinList(examIds));
        }
    }
    return order;
}

Timetable Scheduler::createTimetable(Ordering ordering, const vector<string>& customOrder) const
{
    if (examIds.empty()) {
        throw runtime_error("There are no exams to schedule.");
    }

    vector<int> order = createOrder(ordering, customOrder);
    vector<int> colors = graph.greedyColoring(order);

    Timetable timetable;
    timetable.orderingName = orderingName(ordering);
    timetable.groupStudentIds = groupStudentIds;
    for (int vertex : order) {
        timetable.processingOrder.push_back(examIds[vertex]);
    }

    // Colors start at 0, but time slots are shown to people starting at 1.
    for (size_t vertex = 0; vertex < examIds.size(); vertex++) {
        int slot = colors[vertex] + 1;
        timetable.examSlots[examIds[vertex]] = slot;
        timetable.slotCount = max(timetable.slotCount, slot);
    }
    return timetable;
}
