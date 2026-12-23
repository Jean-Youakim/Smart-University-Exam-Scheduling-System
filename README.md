# Smart University Exam Scheduling System

A C++17 program that manages students, courses, registrations and exams, and automatically builds a
conflict-free exam timetable with the **Greedy Graph Coloring Algorithm**. It has a console version and
a graphical version built with **Qt** (developed in **Qt Creator**). Both use exactly the same core classes.

---

## Table of Contents

- [A. Project Overview](#a-project-overview)
- [B. Project Requirements](#b-project-requirements)
- [C. Project Structure](#c-project-structure)
- [D. Code Explanation](#d-code-explanation)
- [E. Graph Coloring Algorithm](#e-graph-coloring-algorithm)
- [F. Program Execution Flow](#f-program-execution-flow)
- [G. GUI Explanation](#g-gui-explanation)
- [H. Compilation and Execution](#h-compilation-and-execution)
- [I. Example Usage](#i-example-usage)
- [J. Important Implementation Decisions](#j-important-implementation-decisions)
- [K. Potential Presentation and Defense Questions](#k-potential-presentation-and-defense-questions)
- [Assumptions, Limitations and Testing](#assumptions-limitations-and-testing)

---

## A. Project Overview

### What the project does

The system stores a university's **students**, **courses**, **course registrations** (which student takes
which course) and **exams**. From this data it automatically:

1. finds every pair of exams that **cannot** take place at the same time (they share a student),
2. assigns every exam to a **time slot** so that no student ever has two exams at once,
3. reports the timetable, the total number of time slots and all conflicts,
4. saves everything in **JSON files** so the data is still there next time.

### The problem it solves

If a student takes *Programming I* and *Discrete Mathematics*, those two exams must be in different time
slots. With many students and courses it becomes hard to do this by hand while also using **as few
time slots as possible** (a shorter exam period). The program solves this automatically.

### How it works (big picture)

```
 students, courses,        conflict graph                 greedy coloring           timetable
 registrations, exams  ->  (exam = vertex,           ->   (color = time slot)  ->   + reports
 (JSON files)              shared student = edge)                                   + JSON file
```

- Every **exam is a vertex** of a graph.
- Two vertices are connected by an **edge** when the two exams share at least one student.
- The greedy algorithm gives every vertex a **color** so that connected vertices never have the same color.
- Every **color is a time slot**. Exams with the same color can take place at the same time.

### The personal component

The project also asks each 3-student group to enter their **real** courses and exams. The program supports
this with a **group mode**: you type the student IDs of the group members and the program then only
considers those students. It creates a personalized timetable for the group (including each member's own
exam list), compares it with the university's real schedule, and lets you test how different exam
orderings change the number of time slots.

---

## B. Project Requirements

The original project description and how each point is fulfilled:

### Required system features

| Requirement | How it is fulfilled |
|---|---|
| Add, view, modify, delete student details | `Database::addStudent / updateStudent / deleteStudent / getStudents`. Console menu *1. Students*, GUI tab *Students*. |
| Add, view and manage courses and student registrations | `Database::addCourse / updateCourse / deleteCourse / registerStudent / unregisterStudent`. Console menu *2*, GUI tab *Courses & Registrations*. |
| Create, modify and delete examinations | `Database::addExam / updateExam / deleteExam`. Console menu *3*, GUI tab *Exams*. |
| Automatically detect conflicts between exams | The `Scheduler` constructor compares every pair of exams and creates an edge + a `Conflict` record when they share a student. |
| Assign exams to time slots using the Greedy Graph Coloring Algorithm | `Graph::greedyColoring`, called by `Scheduler::createTimetable`. |
| Display the examination timetable and assigned time slots | `timetableReport()` in `Reports.cpp`. |
| Show the total number of time slots required | Line *"Total number of time slots required: N"* of the timetable report (`Timetable::slotCount`). |
| Generate conflict reports | `conflictReport()` shows three tables: a conflict matrix (shared students between every pair of exams), every conflicting pair with its shared students, and each exam's conflicting exams and degree. |
| JSON data storage for students, courses, exams and timetable | `Database::save / load` write and read `data/students.json`, `courses.json`, `exams.json`, `timetable.json`. |

### Technical requirements

| Requirement | How it is fulfilled |
|---|---|
| C++ with OOP | Classes `Student`, `Course`, `Exam`, `Graph`, `Scheduler`, `Database`, `MainWindow` with private data and public member functions. |
| Suggested classes Student, Course, Exam, Graph, Scheduler | All five exist with exactly these names. |
| File handling | `std::ifstream` / `std::ofstream` in `Database.cpp`. |
| JSON | The `nlohmann/json` single-header library (`external/json.hpp`). |
| STL containers | `std::vector`, `std::set`, `std::map`, `std::string`; algorithms `std::find`, `std::shuffle`. |

### Personal component (group of 3)

| Requirement | How it is fulfilled |
|---|---|
| Each member enters their real courses and exams | Normal data entry (students, courses, registrations, exams). Each exam can also store its **actual date/time** from the university's real schedule. |
| Identify conflicts between the members' exams | Conflict report with group member IDs entered: only exams of the group are used, and only shared *group members* create conflicts. |
| Exams that members have in common are not scheduled at the same time as their other exams | Automatic: a shared course connects its exam to the other exams of every member who takes it, so greedy coloring gives them different slots. |
| Generate a personalized timetable that accommodates all three | Generate timetable with group member IDs entered. The report also prints a **personal timetable for each member**. |
| Compare with the university's actual exam schedule | `actualScheduleReport()`: generated slot vs. actual date/time of each exam, number of slots in both, and any clashes in the real schedule. |
| Test different exam orderings and observe the number of time slots | Orderings *Input order*, *Largest degree first*, *Random*, *Custom*, and the *Compare orderings* report that runs all of them. |

### Optional feature

| Requirement | How it is fulfilled |
|---|---|
| GUI | Qt Widgets window in `gui/` with four tabs, built with the Qt Creator project `ExamSchedulerGUI.pro`. It calls the same `Database`, `Scheduler` and `Reports` code as the console. |

---

## C. Project Structure

```
CP2 Project/
├── include/                 Header files (.h) of the core classes
│   ├── Student.h            Student class (ID, name)
│   ├── Course.h             Course class (code, name, registered student IDs)
│   ├── Exam.h               Exam class (ID, course code, actual date/time)
│   ├── Timetable.h          Timetable struct (result of one scheduling run)
│   ├── Graph.h              Graph class + greedy coloring algorithm
│   ├── Scheduler.h          Scheduler class, Ordering enum, Conflict struct
│   ├── Database.h           Database class (all data + JSON storage)
│   ├── Reports.h            Functions that build the text reports
│   └── Utils.h              Small text helpers (trim, split, join)
├── src/                     Source files (.cpp) of the core classes
│   ├── Student.cpp
│   ├── Course.cpp
│   ├── Exam.cpp
│   ├── Graph.cpp            <- the greedy coloring algorithm is here
│   ├── Scheduler.cpp        <- conflict detection and orderings are here
│   ├── Database.cpp
│   ├── Reports.cpp
│   ├── Utils.cpp
│   └── main.cpp             Console program (menus)
├── gui/                     GUI (Qt Widgets)
│   ├── MainWindow.h         Window class: widgets and event handling
│   ├── MainWindow.cpp
│   ├── GraphView.h          Widget that draws the conflict graph colored by time slot
│   ├── GraphView.cpp
│   └── gui_main.cpp         GUI program entry point
├── tests/
│   └── algorithm_tests.cpp  Checks the algorithm against the document's examples
├── external/
│   └── json.hpp             nlohmann/json v3.12.0 (single-header JSON library, MIT license)
├── data/                    JSON data files (sample data included)
│   ├── students.json
│   ├── courses.json
│   ├── exams.json
│   └── timetable.json
├── ExamSchedulerGUI.pro     Qt Creator project file for the GUI (open this in Qt Creator)
├── Makefile                 Build commands for the console program and the tests
├── .gitignore
└── README.md
```

### How the files are connected

```
          main.cpp (console)              MainWindow (GUI)
                 \                           /
                  \------> Reports <--------/        builds text from the results
                  \           |            /
                   \------> Scheduler <---/          conflict graph + timetables
                   \          |   \      /
                    \         |   Graph                greedy coloring
                     \        |
                      \---> Database                   students, courses, exams, timetable
                              |   \
            Student  Course  Exam  Timetable           data classes
                              |
                          json.hpp  ->  data/*.json    file storage
```

- `Database` owns all data. It knows nothing about graphs or user interfaces.
- `Scheduler` reads the `Database`, builds a `Graph` and returns a `Timetable`.
- `Graph` is pure graph code: it knows nothing about exams, only numbered vertices.
- `Reports` turns the results into text.
- `main.cpp` and `MainWindow` only read user input, call the classes above, and show the results.
  This is why the console and the GUI always give identical results.

---

## D. Code Explanation

### Data classes: `Student`, `Course`, `Exam`

These are small classes with private members and getters/setters.

- **`Student`**: `id` and `name`. The ID is the key used everywhere, so there is a `setName` but no `setId`.
- **`Course`**: `code`, `name`, and **`std::set<std::string> studentIds`**, the registrations.
  Registrations are stored *in the course* because conflict detection asks *"which students take this
  exam's course?"* for every exam, and this way the answer is directly available.
  A `std::set` is used because a student can be registered only once (duplicates are impossible) and
  `count()` checks membership quickly.
- **`Exam`**: `id`, `courseCode` and `actualTime`. The exam refers to its course by code (not by pointer),
  which keeps saving and loading simple. `actualTime` is optional: it is the exam's date/time in the
  university's real schedule and is only used by the comparison report (personal component). Several exams
  can belong to the same course (for example a midterm and a final).

### `Timetable` (struct)

The result of one scheduling run:

| Member | Meaning |
|---|---|
| `orderingName` | Which ordering was used, e.g. `"Largest degree first"` |
| `groupStudentIds` | Group members (empty = all students) |
| `processingOrder` | Exam IDs in the order the algorithm visited them |
| `examSlots` | `std::map` exam ID -> slot number (1, 2, 3, ...) |
| `slotCount` | Total number of time slots required |

It is a `struct` (all public) because it is just a bundle of results with no rules to protect.

### `Database`

The `Database` holds `std::vector<Student>`, `std::vector<Course>`, `std::vector<Exam>` and the last
`Timetable`, and provides all add/view/modify/delete operations.

Why it exists: all **validation** rules live in one place, so the console and the GUI cannot behave
differently. Examples of rules:

- IDs and names must not be empty (spaces around the text are removed with `trim`).
- IDs must be unique.
- A registration needs an existing student and course, and cannot be added twice.
- An exam must belong to an existing course.
- Deleting a student also removes them from every course.
- Deleting a course also deletes its exams (an exam without a course makes no sense).

When a rule is broken, the function **throws `std::runtime_error`** with a readable message, e.g.
`"A student with ID S1 already exists."`. The console prints `error.what()`, the GUI shows it in a dialog.
This avoids having to check return values after every call.

**Keeping the timetable valid:** any change that can change the conflicts (registering/unregistering,
deleting a student or course, adding/deleting an exam, changing an exam's course) resets the stored
timetable with `timetable = Timetable();`. Changing a name or an exam's actual time does not affect
conflicts, so the timetable is kept.

**JSON storage:** `save()` converts every object to JSON and writes the four files in `data/`. `load()`
reads them back. A missing file just means "no data yet". A broken file gives a clear error message. The
JSON code is only in `Database.cpp`, so the data classes stay simple and do not depend on the JSON library.

`findStudent / findCourse / findExam` return a **pointer** to the object, or `nullptr` if it does not
exist. This lets callers check "does it exist?" and read the object in one step.

### `Graph`

An undirected graph stored as an **adjacency list**: `std::vector<std::vector<int>> adjacencyList`,
where `adjacencyList[v]` is the list of neighbors of vertex `v`. It provides `addEdge`, `getDegree`
(number of neighbors = number of conflicting exams) and **`greedyColoring`**, the algorithm from the
provided document (see [section E](#e-graph-coloring-algorithm)).

The graph works with vertex **numbers** (0, 1, 2, ...) instead of exam objects. This keeps the algorithm
identical to the document's description and independent of the rest of the program.

### `Scheduler`

The bridge between the data and the algorithm.

- **Constructor** `Scheduler(database, groupMembers)`: builds the conflict graph.
  1. Every exam becomes vertex number `i`; `examIds[i]` remembers which exam it is.
     In group mode, only exams taken by at least one group member are added.
  2. For every pair of exams it collects the shared students. If there is at least one, it adds an edge
     and stores a `Conflict { firstExamId, secondExamId, sharedStudentIds }` for the conflict report.
- **`createOrder(ordering, customOrder)`**: creates the order in which the vertices are visited:
  - *Input order*: 0, 1, 2, ... (the order the exams were created in),
  - *Largest degree first*: exams with the most conflicts first (ties keep input order),
  - *Random*: `std::shuffle` with a random generator,
  - *Custom*: the user's list of exam IDs, which must contain every scheduled exam exactly once.
- **`createTimetable(ordering, customOrder)`**: calls `createOrder`, then `graph.greedyColoring(order)`,
  and converts the colors (0, 1, 2, ...) into slot numbers (1, 2, 3, ...) in a `Timetable`.

The `Ordering` is an `enum class`, which gives the four choices readable names instead of magic numbers.

### `Reports`

Four functions that return a `std::string` (built with `std::ostringstream`):

- `conflictReport`: three text tables (built by the helper `textTable`): the conflict matrix, the
  conflicting pairs with their shared students, and the conflicting exams and degree of every exam,
- `timetableReport`: slots with their exams, total slot count, processing order, plus personal timetables
  for group members,
- `orderingComparisonReport`: runs input order, largest degree first, the custom order (if given) and
  5 random orders, and prints the slot count of each,
- `actualScheduleReport`: compares the generated timetable with the actual dates/times.

Why they return text instead of printing: the console prints the string with `std::cout`, the GUI puts the
same string into a text box. One implementation, two user interfaces.

### `Utils`

`trim` (remove surrounding spaces), `splitList` (`"E1, E2 E3"` becomes `{"E1","E2","E3"}`) and
`joinList` (the reverse). They are needed by several files, so they live in one place.

### `main.cpp` (console)

A text menu. `readLine` reads a whole line with `std::getline` (so names can contain spaces) and trims it.
Menu choices are compared as strings (`choice == "1"`), so wrong input like `abc` cannot break `std::cin`.
Each sub-menu runs its action inside **one** `try/catch` block that prints any error. After every
successful change `database.save()` is called, so data is never lost.

### `MainWindow` (GUI)

See [section G](#g-gui-explanation).

---

## E. Graph Coloring Algorithm

### The idea in simple terms

We color the vertices of a graph so that **two connected vertices never get the same color**, and we try
to use **as few colors as possible**. In our project:

| Graph term | Meaning in the project |
|---|---|
| Vertex | An exam |
| Edge | The two exams share at least one student |
| Color | A time slot |
| Number of colors | Number of time slots required |
| Degree of a vertex | Number of exams this exam conflicts with |

### The greedy algorithm, step by step

The provided document describes the greedy algorithm: visit the vertices **one by one in a chosen order**,
and give each vertex the **smallest color that none of its already colored neighbors has**. A new color is
only used when all existing colors are taken by neighbors.

```
for each vertex v in the chosen order:
    look at the neighbors of v that already have a color
    mark those colors as "used"
    give v the smallest color that is not marked
```

### Data structures used

| Structure | Type | Purpose |
|---|---|---|
| `adjacencyList` | `std::vector<std::vector<int>>` | neighbors of every vertex |
| `order` | `std::vector<int>` | the visiting order of the vertices |
| `colors` | `std::vector<int>` | `colors[v]` = color of `v`, `-1` = not colored yet |
| `usedByNeighbor` | `std::vector<bool>` | `usedByNeighbor[c]` = true if a neighbor has color `c` |

### Our implementation (`src/Graph.cpp`)

```cpp
vector<int> Graph::greedyColoring(const vector<int>& order) const
{
    const int NO_COLOR = -1;
    int vertexCount = getVertexCount();
    vector<int> colors(vertexCount, NO_COLOR);

    for (int vertex : order) {
        vector<bool> usedByNeighbor(vertexCount, false);
        for (int neighbor : adjacencyList[vertex]) {
            if (colors[neighbor] != NO_COLOR) {
                usedByNeighbor[colors[neighbor]] = true;
            }
        }

        int color = 0;
        while (usedByNeighbor[color]) {
            color++;
        }
        colors[vertex] = color;
    }
    return colors;
}
```

Notes:

- Only neighbors that **already** have a color matter. Uncolored neighbors are skipped (`NO_COLOR`).
- `usedByNeighbor` has `vertexCount` entries. A vertex has at most `vertexCount - 1` neighbors, so at
  least one of the colors `0 ... vertexCount - 1` is always free. The `while` loop therefore always stops
  inside the vector.
- The `while` loop finds the **smallest** free color. This is what "reuse a color whenever possible" in
  the document means.

### Where it is called and how it interacts with the program

```
console menu "Generate timetable"  /  GUI button "Generate Timetable"
   -> Scheduler scheduler(database, groupMembers);     // builds the conflict graph
   -> scheduler.createTimetable(ordering, customOrder)
          -> createOrder(...)                          // visiting order
          -> graph.greedyColoring(order)               // THE ALGORITHM
          -> colors converted to slots 1, 2, 3, ... in a Timetable
   -> database.setTimetable(timetable); database.save();   // timetable.json
   -> timetableReport(database, timetable)             // shown to the user
```

`orderingComparisonReport` also calls `createTimetable` several times (once per ordering).

### How the conflict graph is built (`Scheduler` constructor)

```cpp
for (size_t first = 0; first < examIds.size(); first++) {
    for (size_t second = first + 1; second < examIds.size(); second++) {
        // collect the students that both exams have
        ...
        if (!shared.empty()) {
            graph.addEdge(first, second);
            conflicts.push_back({examIds[first], examIds[second], shared});
        }
    }
}
```

Each pair is checked once (`second` starts at `first + 1`).

### Practical example (the earlier demo data = Example 2 of the document)

The earlier demo data (students S1–S6; not the data now in `data/`) was built so that its conflict graph
is **exactly the graph of Example 2** in the algorithm document:

| Vertex in document | Exam | Course |
|---|---|---|
| 0 | E1 | CS101 Programming I |
| 1 | E2 | MATH101 Calculus I |
| 2 | E3 | PHYS101 Physics I |
| 3 | E4 | CS102 Data Structures |
| 4 | E5 | MATH102 Discrete Mathematics |
| 5 | E6 | ENG101 Academic English |

Each student takes two courses and so creates one edge: S1 (E1–E5), S2 (E1–E6), S3 (E2–E4),
S4 (E2–E6), S5 (E3–E4), S6 (E3–E5). These are the document's edges 0–4, 0–5, 1–3, 1–5, 2–3, 2–4.

**Document order 0 → 3 → 1 → 4 → 2 → 5 (Custom order `E1, E4, E2, E5, E3, E6`):**

| Step | Exam | Already colored neighbors | Result |
|---|---|---|---|
| 1 | E1 | none | Slot 1 (Yellow) |
| 2 | E4 | none (E2, E3 not colored yet) | Slot 1 (Yellow) |
| 3 | E2 | E4 = 1 | Slot 2 (Green) |
| 4 | E5 | E1 = 1 | Slot 2 (Green) |
| 5 | E3 | E4 = 1, E5 = 2 | Slot 3 (Purple) |
| 6 | E6 | E1 = 1, E2 = 2 | Slot 3 (Purple) |

Result: **3 time slots**, exactly the document's result (Yellow/Green/Purple).

**Input order E1 → E2 → E3 → E4 → E5 → E6:**

| Step | Exam | Already colored neighbors | Result |
|---|---|---|---|
| 1 | E1 | none | Slot 1 |
| 2 | E2 | none | Slot 1 |
| 3 | E3 | none | Slot 1 |
| 4 | E4 | E2 = 1, E3 = 1 | Slot 2 |
| 5 | E5 | E1 = 1, E3 = 1 | Slot 2 |
| 6 | E6 | E1 = 1, E2 = 1 | Slot 2 |

Result: **2 time slots**. Same graph, same algorithm, different order, different result. This is exactly
what the personal component asks you to observe ("test different exam-ordering choices").

Example 1 of the document (triangle A, B, C plus D connected to A) is checked in
`tests/algorithm_tests.cpp`: A = 0 (Red), B = 1 (Blue), C = 2 (Green), D = 1 (Blue). D takes Blue because
it is the smallest color not used by its only neighbor A.

### Why the order matters, and the limits of greedy

The greedy algorithm is fast, but it does **not always find the minimum** number of colors; the result
depends on the visiting order (as shown above). Finding the true minimum (the *chromatic number*) is an
NP-hard problem, which means no fast method is known for large graphs. Greedy gives a good answer
quickly, and it guarantees at most `maximum degree + 1` slots, because a vertex with `d` neighbors can be
blocked by at most `d` colors.

The orderings do **not** change the algorithm. They only change the input `order`. "Largest degree first"
is the ordering idea known from the Welsh–Powell method: placing the most constrained exams first often
(not always) reduces the number of slots.

### Complexity

With `V` exams, `E` conflicts and `S` students:

- building the graph: every pair of exams, about `V²/2` pairs, each comparing student sets,
- greedy coloring: each vertex creates a `V`-sized `usedByNeighbor` vector, about `O(V² + E)` in total.

This is fast for university-sized data (hundreds of exams).

---

## F. Program Execution Flow

### Console program

1. `main()` creates `Database database("data");` and calls `database.load()`.
   The four JSON files are read into the vectors (missing files = empty data).
2. The main menu loop starts: *Students / Courses and registrations / Exams / Conflicts and timetable / Exit*.
3. The user opens a sub-menu, e.g. *Students → Add*. `readLine` reads the ID and name.
4. `database.addStudent(id, name)` validates and stores the student. If something is invalid, an exception
   is thrown and the menu prints `Error: ...`.
5. On success `database.save()` rewrites the JSON files.
6. For scheduling (*Conflicts and timetable → Generate timetable*):
   1. the user enters group member IDs (or presses Enter for all students),
   2. `Scheduler scheduler(database, members)` builds the conflict graph,
   3. the user chooses an ordering (and types a custom order if chosen),
   4. `scheduler.createTimetable(...)` runs the greedy coloring,
   5. the timetable is stored in the database and saved to `timetable.json`,
   6. `timetableReport(...)` is printed.
7. *Exit* saves once more and ends the program.

### GUI program

1. `gui_main.cpp` creates the `QApplication` object (every Qt GUI program needs exactly one), then creates
   and loads the `Database` the same way as the console.
2. It creates `MainWindow window(database)`. The constructor builds all tabs and widgets, connects every
   button to its action, and fills the lists.
3. `app.exec()` starts Qt's **event loop**: the program now waits for clicks and key presses.
4. When a button is clicked, it emits its `clicked` **signal**; the action connected to it runs through
   `runAction(...)`, which calls the right `Database` / `Scheduler` / `Reports` function.
5. After an action: `database.save()` and `refreshLists()` (and `showReport(...)` for reports).
6. Errors are shown with `QMessageBox::warning(...)`. Closing the window ends `app.exec()` and the program.

---

## G. GUI Explanation

### Framework: Qt (Qt Widgets) and Qt Creator

[Qt](https://www.qt.io) is the most widely used C++ framework for graphical user interfaces. It provides
ready-made widgets: windows (`QMainWindow`), tabs (`QTabWidget`), tables (`QTableWidget`), text fields
(`QLineEdit`), buttons (`QPushButton`), dialogs (`QMessageBox`), and so on.

**Qt Creator** is the IDE made for Qt. The project file `ExamSchedulerGUI.pro` tells it which source
files to compile and that the program uses Qt's `widgets` module. Qt Creator then runs Qt's build tools:
*qmake* (creates the build instructions) and *moc* (the Meta-Object Compiler, which generates the extra
code needed by classes marked with `Q_OBJECT`, such as `MainWindow`).

The widgets are created in C++ code (not with Qt Designer `.ui` files), so the whole GUI can be read and
explained directly from `MainWindow.cpp`. They are arranged with **layouts** (`QHBoxLayout`,
`QVBoxLayout`, `QFormLayout`) instead of fixed pixel positions, so the window resizes properly: each tab
has its table on the left and the input fields and buttons on the right.

### Interface elements

The window has four tabs.

**1. Students**
- List (left): `ID | Name | Registered courses`. Clicking a line copies its ID and name into the fields.
- *Student ID*, *Name* fields.
- **Add**: creates a student from the fields.
- **Update name**: changes the name of the student with that ID.
- **Delete**: deletes the student with that ID (and their registrations).

**2. Courses & Registrations**
- List: `Code | Name | Number of students`. Clicking a line fills *Course code* and *Name* and shows the
  registered students in the lower-right list.
- **Add / Update name / Delete** work like for students (deleting a course deletes its exams).
- *Student ID* + **Register in course** / **Remove from course**: registers or unregisters that student
  in the course whose code is in the *Course code* field.
- *Students registered in this course*: the registrations of that course.

**3. Exams**
- List: `ID | Course | Course name | Actual date/time`. Clicking a line fills the three fields.
- **Create**: new exam. **Update**: changes course code and/or actual date/time. **Delete**: removes it.

**4. Conflicts & Timetable**
- *Group member IDs*: empty = all students. Otherwise e.g. `S1, S3, S5` for the group timetable.
- *Exam ordering*: Input order / Largest degree first / Random / Custom.
- *Custom order*: exam IDs, used when *Custom* is selected and also included in *Compare Orderings*.
- **Conflict Report**: shows all conflicts.
- **Generate Timetable**: runs greedy coloring, saves and shows the timetable.
- **Show Saved Timetable**: shows the timetable stored in `timetable.json`.
- **Compare Orderings**: shows the number of slots for each ordering.
- **Compare With Actual**: compares the saved timetable with the actual dates/times.
- **Show Conflict Graph**: runs greedy coloring with the selected *Exam ordering* (and the *Group member
  IDs* / *Custom order* fields) and opens a window that draws the result (`GraphView`). Each exam is a
  circle filled with the color of the time slot it gets, each conflict is a line labeled with the number
  of shared students, so joined circles never share a color. A dark badge on each circle shows the step
  at which the algorithm visited it, and the legend lists the exams per slot and the visiting order.
  Switch the ordering and click again to see how the coloring changes. The saved timetable is not
  changed (use **Generate Timetable** for that).
- The large text box shows the report (monospace font so the columns line up).

### How user interactions are processed

Qt uses **signals and slots**. A widget *emits a signal* when something happens (a button emits
`clicked`, a table emits `cellClicked(row, column)`), and `connect(...)` attaches code that runs when the
signal is emitted.

Every button is created with `makeButton(label, action)`. The *action* is a small lambda (an unnamed
function written in place) that says what the button does:

```cpp
buttons->addWidget(makeButton("Add", [this]() {
    database.addStudent(text(studentIdInput), text(studentNameInput));
}));
```

`makeButton` connects the button's `clicked` signal to `runAction(action)`:

```cpp
connect(button, &QPushButton::clicked, this, [this, action]() { runAction(action); });
```

`runAction` contains the **one** `try/catch` of the GUI: it runs the action, then saves the data and
refreshes the lists. If the core classes throw a `std::runtime_error`, the message is shown in a
`QMessageBox`, so every error from the core classes appears as a dialog.

Clicking a table row is connected the same way: `cellClicked` calls `studentSelected(row)`,
`courseSelected(row)` or `examSelected(row)`, which copy that row's values into the fields.

### Communication with the C++ backend

The GUI contains **no scheduling logic**. It reads text from the fields, calls the same functions the
console uses (`Database`, `Scheduler`, `Reports`), and displays what they return.

Qt has its own string type, `QString`, while the core classes use `std::string`. Two small helpers in
`MainWindow.cpp` convert between them: `text(input)` (field text → `std::string`) and `qtext(value)`
(`std::string` → `QString`). This keeps the core classes pure standard C++, independent of Qt.

### How results are displayed

- Tables (`QTableWidget`) are refilled by `refreshLists()` after each action, directly from the database
  vectors. Because the tables are filled in vector order, table row `N` is element `N` of the vector,
  which is how a clicked row is mapped back to a student, course or exam. The tables are read-only;
  changes always go through the buttons.
- Reports are strings shown in a read-only `QPlainTextEdit` via `showReport(text)`, with a monospace font
  so the columns line up.

---

## H. Compilation and Execution

The GUI is a Qt program and is built and run from **Qt Creator** (Qt 6, MinGW 64-bit kit). The console
program and the tests do not use Qt and are built with the `Makefile` (MSYS2, g++).

### 1. Install the tools (once)

**For the GUI (Qt and Qt Creator):**

1. Download the **Qt Online Installer** from <https://www.qt.io/download-qt-installer> and sign in with a
   (free) Qt account; choose the open-source version.
2. Choose **Custom installation** and select:
   - *Qt for Development → Qt → Qt 6.x → MinGW 64-bit* (the Qt libraries for the MinGW compiler),
   - *Qt for Development → Build Tools → MinGW 64-bit* (the compiler itself, same version),
   - *Developer Tools → Qt Creator* (selected by default).
3. Keep the default installation folder `C:\Qt` and finish the installation.

**For the console program and the tests (optional):**

1. Install MSYS2 from <https://www.msys2.org> (default folder `C:\msys64`).
2. Open the **MSYS2 UCRT64** terminal and install the compiler and make:

   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make
   ```

3. Add `C:\msys64\ucrt64\bin` to the Windows `PATH` (System settings → Environment variables), so that
   `g++` and `mingw32-make` work in PowerShell / CMD. Check with:

   ```powershell
   g++ --version
   mingw32-make --version
   ```

The JSON library is already included (`external/json.hpp`), so nothing else needs to be installed.

### 2. Build and run the GUI (Qt Creator)

1. Open Qt Creator → **File → Open File or Project…** → select `ExamSchedulerGUI.pro`.
2. On the *Configure Project* page, tick the **Desktop Qt 6.x MinGW 64-bit** kit and click
   **Configure Project**.
3. Press **Run** (the green arrow, bottom left). Qt Creator runs qmake and moc, compiles and starts the
   program. The first build takes longer because `json.hpp` is a large header.

Qt Creator builds in a separate *build folder*, not in the project folder. So that the program still uses
the project's `data` folder, `ExamSchedulerGUI.pro` writes the project's data path into a small header
`project_paths.h` in the build folder, and `gui_main.cpp` uses it when there is no `data` folder where the
program was started. (Writing it into a file instead of passing it on the compiler command line also
works when the path contains spaces, e.g. `CP2 Project`.)

**Running the `.exe` outside Qt Creator:** a Qt program needs Qt's DLLs next to it. Copy
`ExamSchedulerGUI.exe` into an empty folder and run `windeployqt ExamSchedulerGUI.exe` in the
*Qt 6.x (MinGW) command prompt* (from the Start menu); it copies all required DLLs into that folder.

### 3. Build and run the console program and the tests (Makefile)

Open PowerShell (or CMD) **in the project folder**:

```powershell
mingw32-make            # builds ExamScheduler.exe (console program)
mingw32-make test       # builds and runs the algorithm tests
mingw32-make clean      # deletes the .exe files
```

Without `make`, the same command by hand:

```powershell
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -Iexternal src/Student.cpp src/Course.cpp src/Exam.cpp src/Graph.cpp src/Database.cpp src/Scheduler.cpp src/Reports.cpp src/Utils.cpp src/main.cpp -o ExamScheduler.exe -static
```

- `-Iinclude -Iexternal` tell the compiler where the header files are.
- `-static` puts all libraries into the `.exe`, so it runs without extra DLLs.
- The first build takes about 20–40 seconds because `json.hpp` is a large header.

Run it with:

```powershell
.\ExamScheduler.exe
```

The console program reads and writes the **`data` folder next to where it is started**, so run it from the
project folder. If the folder or files do not exist, the program starts with empty data and creates them.

**Starting with your own data:** copy the `data` folder somewhere as a backup of the sample data, then
delete the four files in `data/`. The program starts empty and you can enter your group's real data.

---

## I. Example Usage

The included data: 3 students, 5 courses (COE423 Computer Architecture, COE418 Database Systems, ELE537 Communication
Systems, COE321 Logic Design, GNE303 Engineering Ethics) and 5 exams (E1–E5) with their actual
December 2026 dates/times. A generated timetable (4 time slots) is saved.

The walkthrough below was recorded with the earlier demo data (students S1–S6, courses CS101 etc.),
which reproduces Example 2 of the algorithm document; the steps are the same with the current data.

### 1. Adding data (console)

```
===== Smart University Exam Scheduling System =====
1. Students
...
Choice: 1
--- Students ---
1. Add student
Choice: 1
Student ID: S7
Student name: Gina Lopez
Student added.
```

Registering a student (menu *2. Courses and registrations → 5*):

```
Course code: CS101
Student ID: S7
Student registered.
```

Invalid input is rejected with a message, for example:

```
Error: A student with ID S1 already exists.
Error: Course NOPE was not found.
Error: Student S3 is not registered in CS101.
```

### 2. Conflict report (menu 4 → 1, Enter for all students)

```
===== Conflict Report =====
Scope: all students
Exams considered: 6    Conflicts found: 6

1. Conflict matrix (number of shared students, . = no conflict)
+------------+----+----+----+----+----+----+
| Exam       | E1 | E2 | E3 | E4 | E5 | E6 |
+------------+----+----+----+----+----+----+
| E1 CS101   |  - |  . |  . |  . |  1 |  1 |
| E2 MATH101 |  . |  - |  . |  1 |  . |  1 |
| E3 PHYS101 |  . |  . |  - |  1 |  1 |  . |
| E4 CS102   |  . |  1 |  1 |  - |  . |  . |
| E5 MATH102 |  1 |  . |  1 |  . |  - |  . |
| E6 ENG101  |  1 |  1 |  . |  . |  . |  - |
+------------+----+----+----+----+----+----+

2. Conflicting exam pairs (these exams can never be in the same time slot)
+---+------------+------------+--------+-----------------+
| # | Exam       | Exam       | Shared | Shared students |
+---+------------+------------+--------+-----------------+
| 1 | E1 CS101   | E5 MATH102 |      1 | Alice Martin    |
| 2 | E1 CS101   | E6 ENG101  |      1 | Bob Haddad      |
| 3 | E2 MATH101 | E4 CS102   |      1 | Carla Rossi     |
| 4 | E2 MATH101 | E6 ENG101  |      1 | David Chen      |
| 5 | E3 PHYS101 | E4 CS102   |      1 | Emma Novak      |
| 6 | E3 PHYS101 | E5 MATH102 |      1 | Farid Saleh     |
+---+------------+------------+--------+-----------------+

3. Conflicts per exam (degree = number of conflicting exams)
+------+---------+----------------------+----------------+--------+
| Exam | Course  | Course name          | Conflicts with | Degree |
+------+---------+----------------------+----------------+--------+
| E1   | CS101   | Programming I        | E5, E6         |      2 |
| E2   | MATH101 | Calculus I           | E4, E6         |      2 |
| E3   | PHYS101 | Physics I            | E4, E5         |      2 |
| E4   | CS102   | Data Structures      | E2, E3         |      2 |
| E5   | MATH102 | Discrete Mathematics | E1, E3         |      2 |
| E6   | ENG101  | Academic English     | E1, E2         |      2 |
+------+---------+----------------------+----------------+--------+
```

*Interpretation:* E1 and E5 can never be in the same slot because Alice takes both courses. The degree is
the number of edges of the exam in the graph.

### 3. Generating a timetable (menu 4 → 2, ordering 4 = Custom, order `E1,E4,E2,E5,E3,E6`)

```
===== Examination Timetable =====
Scope: all students
Ordering used: Custom
Processing order: E1 -> E4 -> E2 -> E5 -> E3 -> E6
Total number of time slots required: 3

Time slot 1:
    E1 (CS101 Programming I)
    E4 (CS102 Data Structures)
Time slot 2:
    E2 (MATH101 Calculus I)
    E5 (MATH102 Discrete Mathematics)
Time slot 3:
    E3 (PHYS101 Physics I)
    E6 (ENG101 Academic English)
```

*Interpretation:* exams in the same slot have no common student and can be written at the same time.
The same data with ordering 1 (Input order) needs only **2** slots.

### 4. Comparing orderings (menu 4 → 4)

```
Ordering                Slots   Processing order
Input order             2       E1 -> E2 -> E3 -> E4 -> E5 -> E6
Largest degree first    2       E1 -> E2 -> E3 -> E4 -> E5 -> E6
Custom                  3       E1 -> E4 -> E2 -> E5 -> E3 -> E6
Random #1               2       E3 -> E2 -> E1 -> E6 -> E4 -> E5
Random #2               3       E6 -> E3 -> E4 -> E2 -> E5 -> E1
...
Fewest time slots: 2    Most time slots: 3
The ordering changes the result: greedy coloring does not always find the minimum.
```

(Random rows differ every run.)

### 5. Personal component: group timetable

Enter `S1, S3, S5` as group members and generate a timetable:

```
Scope: group members S1 (Alice Martin), S3 (Carla Rossi), S5 (Emma Novak)
Ordering used: Input order
Processing order: E1 -> E2 -> E3 -> E4 -> E5
Total number of time slots required: 2
...
Personal timetables of the group members:
  S1 (Alice Martin):
      Time slot 1: E1 (CS101 Programming I)
      Time slot 2: E5 (MATH102 Discrete Mathematics)
  S3 (Carla Rossi):
      Time slot 1: E2 (MATH101 Calculus I)
      Time slot 2: E4 (CS102 Data Structures)
  S5 (Emma Novak):
      Time slot 1: E3 (PHYS101 Physics I)
      Time slot 2: E4 (CS102 Data Structures)
```

E6 is not scheduled because no group member takes ENG101. E4 is an exam that two members (S3 and S5) have
in common, so it is kept away from the other exams of both of them.

**With your real data:** add yourselves as students, add your real courses, register each member in their
courses, and create one exam per course with the real date/time from the university schedule in the
*actual date/time* field. Then use your three IDs as group members.

### 6. Comparing with the actual university schedule (menu 4 → 5)

```
Exam        Course      Generated slot    Actual date/time
E1          CS101       Slot 1            2026-01-12 09:00
E2          MATH101     Slot 1            2026-01-12 09:00
E3          PHYS101     Slot 1            2026-01-13 09:00
E4          CS102       Slot 2            2026-01-13 09:00
E5          MATH102     Slot 2            2026-01-14 09:00
E6          ENG101      Slot 2            2026-01-15 09:00

Generated timetable: 2 time slots.
Actual schedule:     4 different dates/times.

Conflicts in the actual schedule (exams sharing students at the same date/time):
    E3 and E4 at 2026-01-13 09:00 (shared: S5 (Emma Novak))
```

*Interpretation:* the generated timetable needs fewer slots than the real one. In the sample data, the
real schedule even places E3 and E4 at the same time although Emma takes both (this was put in the
sample on purpose to show the check). Two actual times count as the same slot when the text is identical.

---

## J. Important Implementation Decisions

| Decision | Why |
|---|---|
| **Adjacency list** for the graph | Each vertex directly knows its neighbors, which is exactly what greedy coloring needs. It uses memory only for existing edges. |
| Graph uses vertex numbers, `Scheduler` maps them to exams (`examIds[i]`) | Keeps the algorithm identical to the document and independent from the exam data. |
| Algorithm in `Graph`, conflict building in `Scheduler` | Graph coloring is a graph problem; knowing what an exam or student is belongs to the scheduler. |
| `std::vector` for students/courses/exams | Keeps the creation order, which is the "input order" for the algorithm, and is easy to iterate. Searching is a simple loop, fast enough for university-sized data. |
| `std::set` for registrations | No duplicate registrations, fast membership check, sorted output. |
| `std::map` for exam → slot | Look up a slot by exam ID; sorted by ID when printed and saved. |
| Registrations stored in `Course` | Conflict detection needs the students of each exam's course. |
| Exceptions for invalid input | All validation happens in `Database`/`Scheduler`; the UIs only need one `try/catch`. |
| Reports return strings | One implementation used by both console and GUI. |
| Four JSON files, saved after each change | Matches "student, course, exam and timetable information" and data is never lost. |
| Timetable reset when conflicts change | A saved timetable never refers to deleted exams or outdated conflicts. |
| IDs are not editable | IDs are used as references (registrations, exams, timetable); changing them would require updating all references. Delete and re-add instead. |
| Group mode instead of a separate "group database" | The personal component reuses all existing features; only the set of considered students changes. |
| Slots are numbers, not dates | The project asks to assign exams to time slots; real dates are only needed for the comparison, so they are stored as text in `actualTime`. |
| nlohmann/json single header | The de facto standard JSON library for C++; one file, no installation, readable syntax. |
| Qt (Qt Widgets) for the GUI, developed in Qt Creator | The standard C++ GUI framework, required by the course; signals/slots keep the event handling short, and layouts make the window resizable. |
| GUI widgets written in code, not Qt Designer `.ui` files | Everything the GUI does can be read and explained directly in `MainWindow.cpp`. |

---

## K. Potential Presentation and Defense Questions

**Project objectives**

1. **What problem does your project solve?**
   It creates an exam timetable in which no student has two exams at the same time, using as few time
   slots as possible, and manages the data needed for it.

2. **How do you model the problem as a graph?**
   Every exam is a vertex. An edge connects two exams that share at least one student. A coloring where
   connected vertices have different colors is a conflict-free timetable, and each color is a time slot.

**Algorithm**

3. **Explain the greedy coloring algorithm.**
   Visit the vertices in a chosen order. For each vertex, mark the colors of its already colored neighbors
   and assign the smallest unmarked color. See `Graph::greedyColoring`.

4. **Why can't two exams in the same slot conflict?**
   A vertex never receives a color used by any already colored neighbor. A neighbor colored later also
   avoids this vertex's color. So two connected vertices never share a color.

5. **Does greedy always give the minimum number of slots?**
   No. The result depends on the order. The document's Example 2 needs 2 slots with input order but 3 with the
   document's order 0, 3, 1, 4, 2, 5. Finding the minimum (chromatic number) is NP-hard.

6. **What is the maximum number of slots greedy can produce?**
   At most `maximum degree + 1`, because a vertex with `d` neighbors can be blocked by at most `d` colors.

7. **What is "Largest degree first" and why use it?**
   It visits exams with the most conflicts first. Those are the hardest to place, so placing them early
   often (not always) needs fewer slots. It is still the same greedy algorithm, only the order differs.

8. **Why is `usedByNeighbor` of size `vertexCount` enough?**
   A vertex has at most `vertexCount - 1` neighbors, so among `vertexCount` colors at least one is free.

9. **What is the time complexity?**
   Building the graph compares all pairs of exams (about `V²/2`). Coloring is `O(V² + E)` in our
   implementation. Both are fast for hundreds of exams.

10. **Where exactly is the algorithm called?**
    In `Scheduler::createTimetable` (`graph.greedyColoring(order)`), which is called from the console menu
    *Generate timetable*, the GUI button *Generate Timetable* and the *Compare orderings* report.

**Data structures and implementation**

11. **Why an adjacency list instead of an adjacency matrix?**
    The algorithm needs "all neighbors of v", which an adjacency list gives directly. A matrix would need
    `V × V` memory and a scan of a full row for each vertex.

12. **Why `std::set` in `Course`?**
    A student can only be registered once; a set prevents duplicates automatically and checks membership
    quickly.

13. **How do you detect conflicts?**
    In the `Scheduler` constructor: for every pair of exams we collect the students taking both courses.
    If at least one exists, we add an edge and a `Conflict` record (used by the conflict report).

14. **How does the JSON storage work?**
    `Database::save` converts each object into a JSON object and writes four files with `std::ofstream`.
    `load` parses them with `json::parse` and rebuilds the objects. Missing files mean empty data; broken
    files give an error message.

15. **What happens when you delete a course that has exams?**
    The exams are deleted too, and the stored timetable is reset because the conflicts have changed.

16. **How do you handle invalid input?**
    `Database` and `Scheduler` throw `std::runtime_error` with a message. The console prints it, the GUI
    shows it in a dialog. Nothing is changed when an error happens.

17. **Why `const Student*` from `findStudent` instead of a reference?**
    A pointer can be `nullptr` when the student does not exist, so one call answers both "does it exist?"
    and "give me the object".

**Personal component**

18. **How does the group timetable work?**
    The `Scheduler` receives the group's student IDs. Only exams taken by a group member become vertices,
    and only shared group members create edges. Then the same greedy algorithm runs. The report also shows
    each member's own exams.

19. **How do you compare with the university's real schedule?**
    Every exam can store its real date/time. The report shows generated slot vs. real time, counts the
    distinct real times, and lists conflicting exams that the real schedule puts at the same time.

**GUI**

20. **How does the GUI communicate with the backend?**
    It calls the same `Database`, `Scheduler` and `Reports` functions as the console. The GUI only reads
    fields and displays results; there is no scheduling logic in it.

21. **What are signals and slots?**
    Qt's way of reacting to events. A widget emits a signal (e.g. a button emits `clicked`), and
    `connect(...)` attaches a function or lambda that runs when the signal is emitted. In `makeButton`,
    each button's `clicked` signal is connected to `runAction(action)`.

22. **What is the difference between Qt and Qt Creator?**
    Qt is the C++ library (the widgets and classes our GUI code uses). Qt Creator is the IDE used to write,
    build and run Qt projects; it reads `ExamSchedulerGUI.pro` and runs qmake, moc and the compiler.

23. **Why does `MainWindow` contain `Q_OBJECT`, and what is moc?**
    `Q_OBJECT` marks a class that takes part in Qt's meta-object system (signals, slots, run-time type
    information). moc (Meta-Object Compiler) reads such classes and generates the extra C++ code for them.
    Qt Creator runs moc automatically, which is why the GUI is built from the `.pro` file and not with a
    plain `g++` command.

24. **Why is the GUI built with Qt Creator but the console with the Makefile?**
    The console program and tests are plain C++ and need no Qt tools. The GUI needs Qt's libraries and moc,
    which the `.pro` file and Qt Creator handle.

**Design decisions and limitations**

25. **Why separate `Database`, `Scheduler`, `Graph` and `Reports`?**
    Each has one responsibility: storing data, building the conflict graph, coloring a graph, and
    formatting results. This lets the console and the GUI share everything.

26. **What are the limitations?**
    Greedy is not guaranteed optimal. There are no room capacities, exam durations, or limits on exams per
    day. Time slots are numbers, not calendar dates. Searching uses linear loops (fine for this size). IDs
    cannot be renamed.

27. **How could the project be extended?**
    Room assignment, a maximum number of exams per day per student, mapping slots to real dates, or
    other ordering strategies. None of these were required, so they were not added.

---

## Assumptions, Limitations and Testing

### Assumptions

- Student IDs, course codes and exam IDs are unique and case-sensitive. They cannot be changed (only names,
  an exam's course and its actual time can).
- "Student details" are ID and name.
- An exam belongs to exactly one course; a course can have several exams.
- The time slots are numbered 1, 2, 3, ... (the project asks for time slots, not calendar dates).
- The "university's actual schedule" is entered as an optional text date/time per exam. Identical text =
  same actual slot.
- The personal timetable considers only the selected group members. Any number of members is accepted;
  the project intends 3.
- Deleting a course deletes its exams; deleting a student removes their registrations.

### Limitations

- Greedy coloring is not always optimal (by design of the algorithm).
- No rooms, durations or calendar constraints.
- Only one timetable (the latest) is stored in `timetable.json`.

### What was tested

- `mingw32-make test`: the algorithm reproduces both examples of the algorithm document exactly
  (Example 1: Red/Blue/Green/Blue; Example 2: Yellow/Yellow/Green/Green/Purple/Purple), plus Scheduler,
  group mode and JSON save/load checks.
- Console: all menu actions, error messages (duplicates, unknown IDs, empty input, invalid custom orders,
  unknown group members), cascading deletes, timetable reset rules, empty data folder and broken JSON files.
- GUI (Qt): the GUI was compiled without warnings and tested in a test harness that clicked the real
  buttons and table rows (adding and deleting a student, a duplicate ID and an unknown group member showing
  the error dialog, selecting rows, generating timetables with the custom and input orders). All four tabs
  were rendered and inspected.