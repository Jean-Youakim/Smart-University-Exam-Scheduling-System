#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>

#include "Course.h"
#include "Exam.h"
#include "Student.h"
#include "Timetable.h"

using namespace std;

// Holds all students, courses, exams and the last generated timetable,
// and stores them in JSON files inside the data folder.
//
// Every operation checks its input. When something is invalid (empty ID, duplicate ID,
// unknown course, ...) a runtime_error with a readable message is thrown,
// so the console and GUI can simply show e.what() to the user.
class Database {
public:
    explicit Database(const string& dataFolder);

    void load();
    void save() const;

    // Students
    void addStudent(const string& id, const string& name);
    void updateStudent(const string& id, const string& newName);
    void deleteStudent(const string& id);
    const vector<Student>& getStudents() const;
    const Student* findStudent(const string& id) const;
    vector<string> getCoursesOfStudent(const string& studentId) const;

    // Courses and registrations
    void addCourse(const string& code, const string& name);
    void updateCourse(const string& code, const string& newName);
    void deleteCourse(const string& code);
    void registerStudent(const string& courseCode, const string& studentId);
    void unregisterStudent(const string& courseCode, const string& studentId);
    const vector<Course>& getCourses() const;
    const Course* findCourse(const string& code) const;

    // Exams
    void addExam(const string& id, const string& courseCode, const string& actualTime);
    void updateExam(const string& id, const string& newCourseCode, const string& newActualTime);
    void deleteExam(const string& id);
    const vector<Exam>& getExams() const;
    const Exam* findExam(const string& id) const;

    // Timetable
    const Timetable& getTimetable() const;
    void setTimetable(const Timetable& newTimetable);

private:
    int indexOfStudent(const string& id) const;
    int indexOfCourse(const string& code) const;
    int indexOfExam(const string& id) const;

    string dataFolder;
    vector<Student> students;
    vector<Course> courses;
    vector<Exam> exams;
    Timetable timetable;
};

#endif
