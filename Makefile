# Build with:  mingw32-make          (console program)
#              mingw32-make test     (runs the algorithm tests)
#
# The GUI is a Qt program: open ExamSchedulerGUI.pro in Qt Creator and press Run.

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude -Iexternal

CORE_SOURCES = src/Student.cpp src/Course.cpp src/Exam.cpp src/Graph.cpp \
               src/Database.cpp src/Scheduler.cpp src/Reports.cpp src/Utils.cpp
CORE_HEADERS = $(wildcard include/*.h)

all: console

console: ExamScheduler.exe

ExamScheduler.exe: $(CORE_SOURCES) $(CORE_HEADERS) src/main.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SOURCES) src/main.cpp -o ExamScheduler.exe -static

AlgorithmTests.exe: $(CORE_SOURCES) $(CORE_HEADERS) tests/algorithm_tests.cpp
	$(CXX) $(CXXFLAGS) $(CORE_SOURCES) tests/algorithm_tests.cpp -o AlgorithmTests.exe -static

test: AlgorithmTests.exe
	./AlgorithmTests.exe

clean:
	-del /Q ExamScheduler.exe AlgorithmTests.exe 2>NUL

.PHONY: all console test clean
