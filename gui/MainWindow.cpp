#include "MainWindow.h"

#include <map>
#include <stdexcept>

#include <QComboBox>
#include <QDialog>
#include <QFontDatabase>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

#include "GraphView.h"
#include "Reports.h"
#include "Scheduler.h"
#include "Utils.h"

using namespace std;

// Qt uses QString, the core classes use string. These two helpers convert between them.
static string text(const QLineEdit* input)
{
    return input->text().toStdString();
}

static QString qtext(const string& value)
{
    return QString::fromStdString(value);
}

// Adds one row to a table, one cell per value.
static void addRow(QTableWidget* table, const vector<string>& values)
{
    int row = table->rowCount();
    table->insertRow(row);
    for (size_t column = 0; column < values.size(); column++) {
        table->setItem(row, static_cast<int>(column), new QTableWidgetItem(qtext(values[column])));
    }
}

static QLabel* makeHint(const QString& message)
{
    QLabel* hint = new QLabel(message);
    hint->setWordWrap(true);
    return hint;
}

MainWindow::MainWindow(Database& database, QWidget* parent)
    : QMainWindow(parent), database(database)
{
    setWindowTitle("Smart University Exam Scheduling System");
    resize(1000, 650);

    QTabWidget* tabs = new QTabWidget();
    tabs->addTab(buildStudentsTab(), "Students");
    tabs->addTab(buildCoursesTab(), "Courses && Registrations");
    tabs->addTab(buildExamsTab(), "Exams");
    tabs->addTab(buildScheduleTab(), "Conflicts && Timetable");
    setCentralWidget(tabs);  // the window takes ownership of the tabs and deletes them when it closes

    refreshLists();
    showReport("Choose an action above. Leave 'Group member IDs' empty to schedule for all students,\n"
               "or enter your group's student IDs (for example S1, S3, S5) for the personal timetable.\n");
}

QPushButton* MainWindow::makeButton(const QString& label, const function<void()>& action)
{
    QPushButton* button = new QPushButton(label);
    // Signal/slot connection: when the button emits "clicked", the lambda runs the action.
    connect(button, &QPushButton::clicked, this, [this, action]() { runAction(action); });
    return button;
}

QTableWidget* MainWindow::makeTable(const QStringList& columnTitles)
{
    QTableWidget* table = new QTableWidget(0, columnTitles.size());
    table->setHorizontalHeaderLabels(columnTitles);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);   // clicking selects the whole line
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);     // read-only: changes go through the buttons
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);  // columns fit their text
    table->horizontalHeader()->setStretchLastSection(true);                         // last column fills the rest
    return table;
}

// ---------------------------------------------------------------- Building the tabs

QWidget* MainWindow::buildStudentsTab()
{
    studentList = makeTable({"ID", "Name", "Registered courses"});
    connect(studentList, &QTableWidget::cellClicked, this, [this](int row, int) { studentSelected(row); });

    studentIdInput = new QLineEdit();
    studentNameInput = new QLineEdit();
    QFormLayout* form = new QFormLayout();
    form->addRow("Student ID:", studentIdInput);
    form->addRow("Name:", studentNameInput);

    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(makeButton("Add", [this]() {
        database.addStudent(text(studentIdInput), text(studentNameInput));
    }));
    buttons->addWidget(makeButton("Update name", [this]() {
        database.updateStudent(text(studentIdInput), text(studentNameInput));
    }));
    buttons->addWidget(makeButton("Delete", [this]() {
        database.deleteStudent(text(studentIdInput));
        studentIdInput->clear();
        studentNameInput->clear();
    }));

    QVBoxLayout* right = new QVBoxLayout();
    right->addLayout(form);
    right->addLayout(buttons);
    right->addWidget(makeHint("Click a student in the list to fill the fields.\n"
                              "The ID identifies the student and cannot be changed.\n"
                              "Deleting a student also removes their registrations."));
    right->addStretch();

    QWidget* tab = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(tab);
    layout->addWidget(studentList, 3);  // the numbers are stretch factors: the list gets 3/5 of the width
    layout->addLayout(right, 2);
    return tab;
}

QWidget* MainWindow::buildCoursesTab()
{
    courseList = makeTable({"Code", "Name", "Number of students"});
    connect(courseList, &QTableWidget::cellClicked, this, [this](int row, int) { courseSelected(row); });

    courseCodeInput = new QLineEdit();
    courseNameInput = new QLineEdit();
    QFormLayout* courseForm = new QFormLayout();
    courseForm->addRow("Course code:", courseCodeInput);
    courseForm->addRow("Name:", courseNameInput);

    QHBoxLayout* courseButtons = new QHBoxLayout();
    courseButtons->addWidget(makeButton("Add", [this]() {
        database.addCourse(text(courseCodeInput), text(courseNameInput));
    }));
    courseButtons->addWidget(makeButton("Update name", [this]() {
        database.updateCourse(text(courseCodeInput), text(courseNameInput));
    }));
    courseButtons->addWidget(makeButton("Delete", [this]() {
        database.deleteCourse(text(courseCodeInput));
        courseCodeInput->clear();
        courseNameInput->clear();
    }));

    registrationStudentInput = new QLineEdit();
    QFormLayout* registrationForm = new QFormLayout();
    registrationForm->addRow("Student ID:", registrationStudentInput);

    QHBoxLayout* registrationButtons = new QHBoxLayout();
    registrationButtons->addWidget(makeButton("Register in course", [this]() {
        database.registerStudent(text(courseCodeInput), text(registrationStudentInput));
    }));
    registrationButtons->addWidget(makeButton("Remove from course", [this]() {
        database.unregisterStudent(text(courseCodeInput), text(registrationStudentInput));
    }));

    courseStudentList = new QListWidget();

    QVBoxLayout* right = new QVBoxLayout();
    right->addLayout(courseForm);
    right->addLayout(courseButtons);
    right->addWidget(makeHint("Deleting a course also deletes its exams."));
    right->addSpacing(15);
    right->addLayout(registrationForm);
    right->addLayout(registrationButtons);
    right->addSpacing(15);
    right->addWidget(new QLabel("Students registered in this course:"));
    right->addWidget(courseStudentList);

    QWidget* tab = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(tab);
    layout->addWidget(courseList, 3);
    layout->addLayout(right, 2);
    return tab;
}

QWidget* MainWindow::buildExamsTab()
{
    examList = makeTable({"ID", "Course", "Course name", "Actual date/time"});
    connect(examList, &QTableWidget::cellClicked, this, [this](int row, int) { examSelected(row); });

    examIdInput = new QLineEdit();
    examCourseInput = new QLineEdit();
    examActualTimeInput = new QLineEdit();
    examActualTimeInput->setPlaceholderText("optional, e.g. 2026-12-15 14:45-16:45");
    QFormLayout* form = new QFormLayout();
    form->addRow("Exam ID:", examIdInput);
    form->addRow("Course code:", examCourseInput);
    form->addRow("Actual date/time:", examActualTimeInput);

    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(makeButton("Create", [this]() {
        database.addExam(text(examIdInput), text(examCourseInput), text(examActualTimeInput));
    }));
    buttons->addWidget(makeButton("Update", [this]() {
        database.updateExam(text(examIdInput), text(examCourseInput), text(examActualTimeInput));
    }));
    buttons->addWidget(makeButton("Delete", [this]() {
        database.deleteExam(text(examIdInput));
        examIdInput->clear();
        examCourseInput->clear();
        examActualTimeInput->clear();
    }));

    QVBoxLayout* right = new QVBoxLayout();
    right->addLayout(form);
    right->addLayout(buttons);
    right->addWidget(makeHint("Actual date/time is optional. It is the exam's time in the university's real "
                              "schedule and is only used by the comparison report."));
    right->addStretch();

    QWidget* tab = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(tab);
    layout->addWidget(examList, 3);
    layout->addLayout(right, 2);
    return tab;
}

QWidget* MainWindow::buildScheduleTab()
{
    groupInput = new QLineEdit();
    groupInput->setPlaceholderText("optional, e.g. S1, S3, S5 (empty = all students)");

    // The position in this list (0, 1, 2, 3) is used in generateTimetable() to pick the Ordering.
    orderingChoice = new QComboBox();
    orderingChoice->addItems({"Input order", "Largest degree first", "Random", "Custom"});

    customOrderInput = new QLineEdit();
    customOrderInput->setPlaceholderText("exam IDs, e.g. E1, E4, E2 (used by 'Custom' and 'Compare Orderings')");

    QFormLayout* form = new QFormLayout();
    form->addRow("Group member IDs:", groupInput);
    form->addRow("Exam ordering:", orderingChoice);
    form->addRow("Custom order:", customOrderInput);

    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(makeButton("Conflict Report", [this]() {
        Scheduler scheduler(database, splitList(text(groupInput)));
        showReport(conflictReport(database, scheduler));
    }));
    buttons->addWidget(makeButton("Generate Timetable", [this]() { generateTimetable(); }));
    buttons->addWidget(makeButton("Show Saved Timetable", [this]() {
        showReport(timetableReport(database, database.getTimetable()));
    }));
    buttons->addWidget(makeButton("Compare Orderings", [this]() {
        Scheduler scheduler(database, splitList(text(groupInput)));
        showReport(orderingComparisonReport(scheduler, splitList(text(customOrderInput))));
    }));
    buttons->addWidget(makeButton("Compare With Actual", [this]() {
        showReport(actualScheduleReport(database, database.getTimetable()));
    }));
    buttons->addWidget(makeButton("Show Conflict Graph", [this]() { showConflictGraph(); }));

    reportDisplay = new QPlainTextEdit();
    reportDisplay->setReadOnly(true);
    reportDisplay->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));  // monospace: columns line up
    reportDisplay->setLineWrapMode(QPlainTextEdit::NoWrap);

    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->addLayout(form);
    layout->addLayout(buttons);
    layout->addWidget(reportDisplay);
    return tab;
}

// ---------------------------------------------------------------- Running actions

void MainWindow::runAction(const function<void()>& action)
{
    // Database, Scheduler and Reports throw runtime_error for invalid input; we show it in a dialog.
    try {
        action();
        database.save();
        refreshLists();
    } catch (const exception& error) {
        QMessageBox::warning(this, "Error", qtext(error.what()));
    }
}

// The ordering picked in the "Exam ordering" box (its position 0, 1, 2, 3 matches the Ordering values).
Ordering MainWindow::selectedOrdering() const
{
    switch (orderingChoice->currentIndex()) {
    case 1:
        return Ordering::LargestDegreeFirst;
    case 2:
        return Ordering::Random;
    case 3:
        return Ordering::Custom;
    default:
        return Ordering::InputOrder;
    }
}

void MainWindow::generateTimetable()
{
    Scheduler scheduler(database, splitList(text(groupInput)));
    database.setTimetable(scheduler.createTimetable(selectedOrdering(), splitList(text(customOrderInput))));
    showReport(timetableReport(database, database.getTimetable()));
}

// Runs greedy coloring with the selected ordering (and group / custom order fields) and opens a window
// that draws the conflict graph, each exam colored by the time slot it gets with that ordering.
// It only shows the result: the saved timetable is not changed (use "Generate Timetable" for that).
void MainWindow::showConflictGraph()
{
    Scheduler scheduler(database, splitList(text(groupInput)));
    Timetable timetable = scheduler.createTimetable(selectedOrdering(), splitList(text(customOrderInput)));

    // visitStep[examId] = 1 for the first exam the algorithm colored, 2 for the second, ...
    map<string, int> visitStep;
    for (size_t step = 0; step < timetable.processingOrder.size(); step++) {
        visitStep[timetable.processingOrder[step]] = static_cast<int>(step) + 1;
    }

    vector<GraphNode> nodes;
    map<string, int> nodeIndex;  // exam ID -> position in nodes
    for (const string& examId : scheduler.getExamIds()) {
        const Exam* exam = database.findExam(examId);
        nodeIndex[examId] = static_cast<int>(nodes.size());
        nodes.push_back({examId, exam != nullptr ? exam->getCourseCode() : "?",
                         timetable.examSlots[examId], visitStep[examId]});
    }

    vector<GraphEdge> edges;
    for (const Conflict& conflict : scheduler.getConflicts()) {
        edges.push_back({nodeIndex[conflict.firstExamId], nodeIndex[conflict.secondExamId],
                         static_cast<int>(conflict.sharedStudentIds.size())});
    }

    string title = "Greedy coloring with \"" + timetable.orderingName + "\": " +
                   to_string(timetable.slotCount) + " time slots";
    string visitingOrder;
    for (size_t step = 0; step < timetable.processingOrder.size(); step++) {
        visitingOrder += (step > 0 ? " -> " : "") + timetable.processingOrder[step];
    }

    GraphView* view = new GraphView();
    view->setGraph(nodes, edges, title, visitingOrder);

    QDialog* window = new QDialog(this);
    window->setAttribute(Qt::WA_DeleteOnClose);  // freed automatically when closed
    window->setWindowTitle("Conflict Graph");
    QVBoxLayout* layout = new QVBoxLayout(window);
    layout->addWidget(view);
    window->resize(1000, 680);
    window->show();
}

// ---------------------------------------------------------------- Showing data

void MainWindow::refreshLists()
{
    // The tables are refilled from the vectors in the same order, so table row N is element N.
    studentList->setRowCount(0);
    for (const Student& student : database.getStudents()) {
        addRow(studentList, {student.getId(), student.getName(),
                             joinList(database.getCoursesOfStudent(student.getId()))});
    }

    courseList->setRowCount(0);
    for (const Course& course : database.getCourses()) {
        addRow(courseList, {course.getCode(), course.getName(),
                            to_string(course.getStudentIds().size()) + " students"});
    }

    examList->setRowCount(0);
    for (const Exam& exam : database.getExams()) {
        const Course* course = database.findCourse(exam.getCourseCode());
        string courseName = (course != nullptr) ? course->getName() : "?";
        addRow(examList, {exam.getId(), exam.getCourseCode(), courseName, exam.getActualTime()});
    }

    showCourseStudents();
}

// Shows the registered students of the course whose code is in the "Course code" field.
void MainWindow::showCourseStudents()
{
    courseStudentList->clear();
    const Course* course = database.findCourse(text(courseCodeInput));
    if (course == nullptr) {
        return;
    }
    for (const string& studentId : course->getStudentIds()) {
        const Student* student = database.findStudent(studentId);
        string name = (student != nullptr) ? student->getName() : "?";
        courseStudentList->addItem(qtext(studentId + "  " + name));
    }
}

void MainWindow::showReport(const string& report)
{
    reportDisplay->setPlainText(qtext(report));
}

void MainWindow::studentSelected(int row)
{
    const Student& student = database.getStudents()[row];
    studentIdInput->setText(qtext(student.getId()));
    studentNameInput->setText(qtext(student.getName()));
}

void MainWindow::courseSelected(int row)
{
    const Course& course = database.getCourses()[row];
    courseCodeInput->setText(qtext(course.getCode()));
    courseNameInput->setText(qtext(course.getName()));
    showCourseStudents();
}

void MainWindow::examSelected(int row)
{
    const Exam& exam = database.getExams()[row];
    examIdInput->setText(qtext(exam.getId()));
    examCourseInput->setText(qtext(exam.getCourseCode()));
    examActualTimeInput->setText(qtext(exam.getActualTime()));
}
