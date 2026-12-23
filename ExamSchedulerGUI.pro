# Qt Creator project for the GUI version of the Smart University Exam Scheduling System.
# Open this file in Qt Creator (File > Open File or Project), choose a kit, then press Run.

QT += widgets
CONFIG += c++17
TARGET = ExamSchedulerGUI
TEMPLATE = app

INCLUDEPATH += include external gui

# Lets the program find the project's data folder when Qt Creator runs it from the build folder.
# The path is written into a generated header in the build folder, so it may contain spaces.
PATHS_HEADER = "$${LITERAL_HASH}define PROJECT_DATA_FOLDER \"$$PWD/data\""
write_file($$OUT_PWD/project_paths.h, PATHS_HEADER)|error("Could not write project_paths.h")
INCLUDEPATH += $$OUT_PWD

# Core classes (shared with the console program, unchanged)
SOURCES += \
    src/Student.cpp \
    src/Course.cpp \
    src/Exam.cpp \
    src/Graph.cpp \
    src/Database.cpp \
    src/Scheduler.cpp \
    src/Reports.cpp \
    src/Utils.cpp

HEADERS += \
    include/Student.h \
    include/Course.h \
    include/Exam.h \
    include/Timetable.h \
    include/Graph.h \
    include/Scheduler.h \
    include/Database.h \
    include/Reports.h \
    include/Utils.h

# Qt GUI
SOURCES += \
    gui/MainWindow.cpp \
    gui/GraphView.cpp \
    gui/gui_main.cpp

HEADERS += \
    gui/MainWindow.h \
    gui/GraphView.h
