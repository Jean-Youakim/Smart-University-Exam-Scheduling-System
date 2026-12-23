// Checks Graph::greedyColoring against the two examples of the
// "Graph Coloring Algorithm Explained" document, and checks the Scheduler on a small database.

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "Database.h"
#include "Graph.h"
#include "Scheduler.h"

using namespace std;

static int failures = 0;

static void check(bool condition, const string& description)
{
    cout << (condition ? "[PASS] " : "[FAIL] ") << description << "\n";
    if (!condition) {
        failures++;
    }
}

static void testExample1()
{
    // A, B, C form a triangle and D is connected only to A.
    const int A = 0, B = 1, C = 2, D = 3;
    Graph graph(4);
    graph.addEdge(A, B);
    graph.addEdge(A, C);
    graph.addEdge(B, C);
    graph.addEdge(A, D);

    vector<int> colors = graph.greedyColoring({A, B, C, D});
    // 0 = Red, 1 = Blue, 2 = Green
    check(colors[A] == 0, "Example 1: A gets Red (color 0)");
    check(colors[B] == 1, "Example 1: B gets Blue (color 1)");
    check(colors[C] == 2, "Example 1: C gets Green (color 2)");
    check(colors[D] == 1, "Example 1: D reuses Blue (color 1)");
}

static void testExample2()
{
    // Edges read from the picture: 0-4, 0-5, 1-3, 1-5, 2-3, 2-4.
    Graph graph(6);
    graph.addEdge(0, 4);
    graph.addEdge(0, 5);
    graph.addEdge(1, 3);
    graph.addEdge(1, 5);
    graph.addEdge(2, 3);
    graph.addEdge(2, 4);

    // Order from the document: 0 -> 3 -> 1 -> 4 -> 2 -> 5
    vector<int> colors = graph.greedyColoring({0, 3, 1, 4, 2, 5});
    // 0 = Yellow, 1 = Green, 2 = Purple
    check(colors[0] == 0 && colors[3] == 0, "Example 2: vertices 0 and 3 are Yellow");
    check(colors[1] == 1 && colors[4] == 1, "Example 2: vertices 1 and 4 are Green");
    check(colors[2] == 2 && colors[5] == 2, "Example 2: vertices 2 and 5 are Purple");

    // The same graph in the order 0, 1, 2, 3, 4, 5 needs only 2 colors: the order matters.
    vector<int> inputOrderColors = graph.greedyColoring({0, 1, 2, 3, 4, 5});
    int maxColor = 0;
    for (int color : inputOrderColors) {
        maxColor = max(maxColor, color);
    }
    check(maxColor + 1 == 2, "Example 2 graph with order 0..5 needs only 2 colors");
}

static void testScheduler()
{
    string folder = "test_data_tmp";
    filesystem::remove_all(folder);

    Database database(folder);
    database.addStudent("S1", "Alice");
    database.addStudent("S2", "Bob");
    database.addStudent("S3", "Carla");
    database.addCourse("C1", "Course 1");
    database.addCourse("C2", "Course 2");
    database.addCourse("C3", "Course 3");
    database.registerStudent("C1", "S1");
    database.registerStudent("C2", "S1");  // S1 links C1 and C2
    database.registerStudent("C2", "S2");
    database.registerStudent("C3", "S2");  // S2 links C2 and C3
    database.registerStudent("C3", "S3");
    database.addExam("E1", "C1", "Mon 09:00");
    database.addExam("E2", "C2", "Mon 09:00");
    database.addExam("E3", "C3", "Tue 09:00");

    Scheduler scheduler(database);
    check(scheduler.getConflicts().size() == 2, "Scheduler: 2 conflicts (E1-E2 and E2-E3)");

    Timetable timetable = scheduler.createTimetable(Ordering::InputOrder);
    check(timetable.slotCount == 2, "Scheduler: a path of 3 exams needs 2 time slots");
    check(timetable.examSlots["E1"] != timetable.examSlots["E2"], "Scheduler: E1 and E2 are in different slots");
    check(timetable.examSlots["E2"] != timetable.examSlots["E3"], "Scheduler: E2 and E3 are in different slots");

    // Group mode with only S3: just E3 is scheduled and there are no conflicts.
    Scheduler groupScheduler(database, {"S3"});
    check(groupScheduler.getExamIds().size() == 1 && groupScheduler.getConflicts().empty(),
          "Scheduler (group S3): only E3, no conflicts");

    // Save and load again: the data must be the same.
    database.setTimetable(timetable);
    database.save();
    Database loaded(folder);
    loaded.load();
    check(loaded.getStudents().size() == 3 && loaded.getCourses().size() == 3 && loaded.getExams().size() == 3,
          "JSON: students, courses and exams are loaded back");
    check(loaded.findCourse("C2")->getStudentIds().size() == 2, "JSON: registrations are loaded back");
    check(loaded.getTimetable().slotCount == 2 && loaded.getTimetable().examSlots.at("E3") == timetable.examSlots["E3"],
          "JSON: timetable is loaded back");

    filesystem::remove_all(folder);
}

int main()
{
    testExample1();
    testExample2();
    testScheduler();

    cout << "\n" << (failures == 0 ? "All tests passed." : to_string(failures) + " test(s) failed.") << "\n";
    return failures == 0 ? 0 : 1;
}
