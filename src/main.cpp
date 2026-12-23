// Console version of the Smart University Exam Scheduling System.

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>

#include "Database.h"
#include "Reports.h"
#include "Scheduler.h"
#include "Utils.h"

using namespace std;

static string readLine(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput ended. Goodbye.\n";
        exit(0);
    }
    return trim(line);
}

static vector<string> readGroupMembers()
{
    return splitList(readLine("Group member student IDs, separated by commas (press Enter for all students): "));
}

// ---------------------------------------------------------------- Students

static void showStudents(const Database& database)
{
    if (database.getStudents().empty()) {
        cout << "No students yet.\n";
        return;
    }
    cout << left << setw(10) << "ID" << setw(25) << "Name" << "Registered courses\n";
    for (const Student& student : database.getStudents()) {
        cout << left << setw(10) << student.getId() << setw(25) << student.getName()
                  << joinList(database.getCoursesOfStudent(student.getId())) << "\n";
    }
}

static void studentsMenu(Database& database)
{
    while (true) {
        cout << "\n--- Students ---\n"
                  << "1. Add student\n"
                  << "2. View all students\n"
                  << "3. Modify student name\n"
                  << "4. Delete student\n"
                  << "0. Back\n";
        string choice = readLine("Choice: ");

        try {
            if (choice == "0") {
                return;
            } else if (choice == "1") {
                string id = readLine("Student ID: ");
                string name = readLine("Student name: ");
                database.addStudent(id, name);
                database.save();
                cout << "Student added.\n";
            } else if (choice == "2") {
                showStudents(database);
            } else if (choice == "3") {
                string id = readLine("Student ID: ");
                string name = readLine("New name: ");
                database.updateStudent(id, name);
                database.save();
                cout << "Student updated.\n";
            } else if (choice == "4") {
                string id = readLine("Student ID: ");
                database.deleteStudent(id);
                database.save();
                cout << "Student deleted (and removed from all courses).\n";
            } else {
                cout << "Unknown choice.\n";
            }
        } catch (const exception& error) {
            cout << "Error: " << error.what() << "\n";
        }
    }
}

// ---------------------------------------------------------------- Courses

static void showCourses(const Database& database)
{
    if (database.getCourses().empty()) {
        cout << "No courses yet.\n";
        return;
    }
    cout << left << setw(10) << "Code" << setw(28) << "Name" << "Registered students\n";
    for (const Course& course : database.getCourses()) {
        vector<string> studentIds(course.getStudentIds().begin(), course.getStudentIds().end());
        cout << left << setw(10) << course.getCode() << setw(28) << course.getName()
                  << joinList(studentIds) << "\n";
    }
}

static void coursesMenu(Database& database)
{
    while (true) {
        cout << "\n--- Courses and registrations ---\n"
                  << "1. Add course\n"
                  << "2. View all courses\n"
                  << "3. Modify course name\n"
                  << "4. Delete course (its exams are deleted too)\n"
                  << "5. Register a student in a course\n"
                  << "6. Remove a student from a course\n"
                  << "0. Back\n";
        string choice = readLine("Choice: ");

        try {
            if (choice == "0") {
                return;
            } else if (choice == "1") {
                string code = readLine("Course code: ");
                string name = readLine("Course name: ");
                database.addCourse(code, name);
                database.save();
                cout << "Course added.\n";
            } else if (choice == "2") {
                showCourses(database);
            } else if (choice == "3") {
                string code = readLine("Course code: ");
                string name = readLine("New name: ");
                database.updateCourse(code, name);
                database.save();
                cout << "Course updated.\n";
            } else if (choice == "4") {
                string code = readLine("Course code: ");
                database.deleteCourse(code);
                database.save();
                cout << "Course deleted.\n";
            } else if (choice == "5") {
                string code = readLine("Course code: ");
                string studentId = readLine("Student ID: ");
                database.registerStudent(code, studentId);
                database.save();
                cout << "Student registered.\n";
            } else if (choice == "6") {
                string code = readLine("Course code: ");
                string studentId = readLine("Student ID: ");
                database.unregisterStudent(code, studentId);
                database.save();
                cout << "Student removed from the course.\n";
            } else {
                cout << "Unknown choice.\n";
            }
        } catch (const exception& error) {
            cout << "Error: " << error.what() << "\n";
        }
    }
}

// ---------------------------------------------------------------- Exams

static void showExams(const Database& database)
{
    if (database.getExams().empty()) {
        cout << "No exams yet.\n";
        return;
    }
    cout << left << setw(10) << "Exam ID" << setw(10) << "Course" << setw(28) << "Course name"
              << "Actual date/time\n";
    for (const Exam& exam : database.getExams()) {
        const Course* course = database.findCourse(exam.getCourseCode());
        cout << left << setw(10) << exam.getId() << setw(10) << exam.getCourseCode()
                  << setw(28) << (course != nullptr ? course->getName() : "?")
                  << (exam.getActualTime().empty() ? "-" : exam.getActualTime()) << "\n";
    }
}

static void examsMenu(Database& database)
{
    while (true) {
        cout << "\n--- Exams ---\n"
                  << "1. Create exam\n"
                  << "2. View all exams\n"
                  << "3. Modify exam\n"
                  << "4. Delete exam\n"
                  << "0. Back\n";
        string choice = readLine("Choice: ");

        try {
            if (choice == "0") {
                return;
            } else if (choice == "1") {
                string id = readLine("Exam ID: ");
                string courseCode = readLine("Course code: ");
                string actualTime = readLine("Actual university date/time (optional, press Enter to skip): ");
                database.addExam(id, courseCode, actualTime);
                database.save();
                cout << "Exam created.\n";
            } else if (choice == "2") {
                showExams(database);
            } else if (choice == "3") {
                string id = readLine("Exam ID: ");
                const Exam* exam = database.findExam(id);
                if (exam == nullptr) {
                    cout << "Exam " << id << " was not found.\n";
                    continue;
                }
                string courseCode = readLine("New course code [" + exam->getCourseCode() + "] (Enter keeps it): ");
                string actualTime = readLine("New actual date/time [" + exam->getActualTime() +
                                                  "] (Enter keeps it, '-' clears it): ");
                if (courseCode.empty()) {
                    courseCode = exam->getCourseCode();
                }
                if (actualTime.empty()) {
                    actualTime = exam->getActualTime();
                } else if (actualTime == "-") {
                    actualTime = "";
                }
                database.updateExam(id, courseCode, actualTime);
                database.save();
                cout << "Exam updated.\n";
            } else if (choice == "4") {
                string id = readLine("Exam ID: ");
                database.deleteExam(id);
                database.save();
                cout << "Exam deleted.\n";
            } else {
                cout << "Unknown choice.\n";
            }
        } catch (const exception& error) {
            cout << "Error: " << error.what() << "\n";
        }
    }
}

// ---------------------------------------------------------------- Scheduling

static Ordering readOrdering()
{
    cout << "Exam ordering:\n"
              << "  1. Input order (order in which the exams were created)\n"
              << "  2. Largest degree first (exams with the most conflicts first)\n"
              << "  3. Random order\n"
              << "  4. Custom order (you type the exam IDs)\n";
    while (true) {
        string choice = readLine("Ordering: ");
        if (choice == "1") return Ordering::InputOrder;
        if (choice == "2") return Ordering::LargestDegreeFirst;
        if (choice == "3") return Ordering::Random;
        if (choice == "4") return Ordering::Custom;
        cout << "Please choose 1, 2, 3 or 4.\n";
    }
}

static void schedulingMenu(Database& database)
{
    while (true) {
        cout << "\n--- Conflicts and timetable ---\n"
                  << "1. Conflict report\n"
                  << "2. Generate timetable (greedy graph coloring)\n"
                  << "3. Display current timetable\n"
                  << "4. Compare exam orderings (effect on number of time slots)\n"
                  << "5. Compare current timetable with the university's actual schedule\n"
                  << "0. Back\n"
                  << "Tip: enter group member IDs to work only with your group (personal component).\n";
        string choice = readLine("Choice: ");

        try {
            if (choice == "0") {
                return;
            } else if (choice == "1") {
                Scheduler scheduler(database, readGroupMembers());
                cout << "\n" << conflictReport(database, scheduler);
            } else if (choice == "2") {
                Scheduler scheduler(database, readGroupMembers());
                Ordering ordering = readOrdering();
                vector<string> customOrder;
                if (ordering == Ordering::Custom) {
                    cout << "Exams to order: " << joinList(scheduler.getExamIds()) << "\n";
                    customOrder = splitList(readLine("Custom order (exam IDs separated by commas): "));
                }
                database.setTimetable(scheduler.createTimetable(ordering, customOrder));
                database.save();
                cout << "\n" << timetableReport(database, database.getTimetable());
            } else if (choice == "3") {
                cout << "\n" << timetableReport(database, database.getTimetable());
            } else if (choice == "4") {
                Scheduler scheduler(database, readGroupMembers());
                cout << "Exams: " << joinList(scheduler.getExamIds()) << "\n";
                vector<string> customOrder =
                    splitList(readLine("Optional custom order to include (press Enter to skip): "));
                cout << "\n" << orderingComparisonReport(scheduler, customOrder);
            } else if (choice == "5") {
                cout << "\n" << actualScheduleReport(database, database.getTimetable());
            } else {
                cout << "Unknown choice.\n";
            }
        } catch (const exception& error) {
            cout << "Error: " << error.what() << "\n";
        }
    }
}

int main()
{
    Database database("data");
    try {
        database.load();
    } catch (const exception& error) {
        cout << "Error while loading the data: " << error.what() << "\n";
        return 1;
    }

    while (true) {
        cout << "\n===== Smart University Exam Scheduling System =====\n"
                  << "1. Students\n"
                  << "2. Courses and registrations\n"
                  << "3. Exams\n"
                  << "4. Conflicts and timetable\n"
                  << "0. Exit\n";
        string choice = readLine("Choice: ");

        if (choice == "1") {
            studentsMenu(database);
        } else if (choice == "2") {
            coursesMenu(database);
        } else if (choice == "3") {
            examsMenu(database);
        } else if (choice == "4") {
            schedulingMenu(database);
        } else if (choice == "0") {
            try {
                database.save();
                cout << "All data is saved in the data folder. Goodbye.\n";
            } catch (const exception& error) {
                cout << "Error while saving: " << error.what() << "\n";
            }
            return 0;
        } else {
            cout << "Unknown choice.\n";
        }
    }
}
