#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <functional>
#include <string>
#include <vector>

#include <QMainWindow>
#include <QStringList>

#include "Database.h"
#include "Scheduler.h"

using namespace std;

class QComboBox;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QTableWidget;

// The main GUI window (Qt Widgets). It only reads the input fields, calls the Database / Scheduler / Reports
// code (the same code the console program uses) and shows the results.
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(Database& database, QWidget* parent = nullptr);

private:
    QWidget* buildStudentsTab();
    QWidget* buildCoursesTab();
    QWidget* buildExamsTab();
    QWidget* buildScheduleTab();

    // Creates a button and connects its "clicked" signal to an action.
    QPushButton* makeButton(const QString& label, const function<void()>& action);
    QTableWidget* makeTable(const QStringList& columnTitles);

    // Runs an action inside one try/catch: on success the data is saved and the lists are refreshed,
    // on error (runtime_error from Database / Scheduler) the message is shown in a dialog.
    void runAction(const function<void()>& action);

    void refreshLists();
    void showCourseStudents();
    void showReport(const string& text);

    void studentSelected(int row);
    void courseSelected(int row);
    void examSelected(int row);
    Ordering selectedOrdering() const;
    void generateTimetable();
    void showConflictGraph();

    Database& database;

    // Students tab
    QTableWidget* studentList;
    QLineEdit* studentIdInput;
    QLineEdit* studentNameInput;

    // Courses tab
    QTableWidget* courseList;
    QLineEdit* courseCodeInput;
    QLineEdit* courseNameInput;
    QLineEdit* registrationStudentInput;
    QListWidget* courseStudentList;

    // Exams tab
    QTableWidget* examList;
    QLineEdit* examIdInput;
    QLineEdit* examCourseInput;
    QLineEdit* examActualTimeInput;

    // Conflicts & Timetable tab
    QLineEdit* groupInput;
    QComboBox* orderingChoice;
    QLineEdit* customOrderInput;
    QPlainTextEdit* reportDisplay;
};

#endif
