# Smart University Exam Scheduling System

A C++17 application that creates conflict-free university exam timetables using greedy graph coloring.

The system includes both a console interface and a Qt graphical interface. Both use the same core classes and JSON data files.

## Features

- Manage students, courses, registrations, and exams
- Detect conflicts when two exams have students in common
- Generate timetables with the greedy graph-coloring algorithm
- Compare exam orderings and time-slot counts
- Create a personalized timetable for a group of students
- Compare the generated timetable with an actual university schedule
- Save and load data from JSON files
- Run a console or Qt GUI application

## How It Works

Each exam is represented as a graph vertex. An edge connects two exams that share at least one student. Greedy coloring assigns a time slot to each exam while ensuring that conflicting exams receive different slots.

```text
Students + courses + registrations + exams
                    |
                    v
            Conflict graph
                    |
                    v
       Greedy graph coloring
                    |
                    v
             Timetable report
```

## Project Structure

```text
include/       Core class headers
src/           Core implementation and console entry point
gui/           Qt Widgets interface
tests/         Algorithm tests
external/      nlohmann/json header
data/          JSON data files
ExamSchedulerGUI.pro   Qt Creator project
Makefile               Console and test build commands
```

## Requirements

- C++17 compiler
- Make or `mingw32-make` for the console version
- Qt 6 and Qt Creator for the GUI

## Build and Run

### Console

Open a terminal in the project directory:

```powershell
mingw32-make
.\ExamScheduler.exe
```

Run the tests:

```powershell
mingw32-make test
```

### GUI

1. Open `ExamSchedulerGUI.pro` in Qt Creator.
2. Select a Qt 6 MinGW kit.
3. Click **Run**.

## Data

The application reads and writes JSON files in `data/`:

- `students.json`
- `courses.json`
- `exams.json`
- `timetable.json`

Delete these files to start with empty data. The sample files can be restored from the repository if needed.

## Testing

The test suite covers:

- Graph coloring examples
- Conflict detection
- Scheduler behavior
- Group timetables
- JSON save/load operations

Run it with `mingw32-make test`.

## Limitations

- Greedy coloring does not always find the minimum number of time slots.
- The system does not schedule rooms or durations.
- The generated timetable stores only numbered time slots, not dates and times.
