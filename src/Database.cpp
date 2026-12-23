#include "Database.h"

#include <filesystem>
#include <fstream>
#include <stdexcept>

#include "Utils.h"
#include "json.hpp"

using namespace std;

using json = nlohmann::json;

Database::Database(const string& dataFolder)
    : dataFolder(dataFolder)
{
}

// ---------------------------------------------------------------- Students

void Database::addStudent(const string& id, const string& name)
{
    string cleanId = trim(id);
    string cleanName = trim(name);
    if (cleanId.empty() || cleanName.empty()) {
        throw runtime_error("Student ID and name must not be empty.");
    }
    if (indexOfStudent(cleanId) != -1) {
        throw runtime_error("A student with ID " + cleanId + " already exists.");
    }
    students.push_back(Student(cleanId, cleanName));
}

void Database::updateStudent(const string& id, const string& newName)
{
    string cleanId = trim(id);
    string cleanName = trim(newName);
    int index = indexOfStudent(cleanId);
    if (index == -1) {
        throw runtime_error("Student " + cleanId + " was not found.");
    }
    if (cleanName.empty()) {
        throw runtime_error("Student name must not be empty.");
    }
    students[index].setName(cleanName);
}

void Database::deleteStudent(const string& id)
{
    string cleanId = trim(id);
    int index = indexOfStudent(cleanId);
    if (index == -1) {
        throw runtime_error("Student " + cleanId + " was not found.");
    }
    students.erase(students.begin() + index);

    // The student's registrations disappear too, so the conflicts may change.
    for (Course& course : courses) {
        course.removeStudent(cleanId);
    }
    timetable = Timetable();
}

const vector<Student>& Database::getStudents() const
{
    return students;
}

const Student* Database::findStudent(const string& id) const
{
    int index = indexOfStudent(trim(id));
    if (index == -1) {
        return nullptr;
    }
    return &students[index];
}

vector<string> Database::getCoursesOfStudent(const string& studentId) const
{
    vector<string> courseCodes;
    for (const Course& course : courses) {
        if (course.hasStudent(studentId)) {
            courseCodes.push_back(course.getCode());
        }
    }
    return courseCodes;
}

// ---------------------------------------------------------------- Courses

void Database::addCourse(const string& code, const string& name)
{
    string cleanCode = trim(code);
    string cleanName = trim(name);
    if (cleanCode.empty() || cleanName.empty()) {
        throw runtime_error("Course code and name must not be empty.");
    }
    if (indexOfCourse(cleanCode) != -1) {
        throw runtime_error("A course with code " + cleanCode + " already exists.");
    }
    courses.push_back(Course(cleanCode, cleanName));
}

void Database::updateCourse(const string& code, const string& newName)
{
    string cleanCode = trim(code);
    string cleanName = trim(newName);
    int index = indexOfCourse(cleanCode);
    if (index == -1) {
        throw runtime_error("Course " + cleanCode + " was not found.");
    }
    if (cleanName.empty()) {
        throw runtime_error("Course name must not be empty.");
    }
    courses[index].setName(cleanName);
}

void Database::deleteCourse(const string& code)
{
    string cleanCode = trim(code);
    int index = indexOfCourse(cleanCode);
    if (index == -1) {
        throw runtime_error("Course " + cleanCode + " was not found.");
    }
    courses.erase(courses.begin() + index);

    // An exam cannot exist without its course, so the course's exams are deleted as well.
    for (int i = static_cast<int>(exams.size()) - 1; i >= 0; i--) {
        if (exams[i].getCourseCode() == cleanCode) {
            exams.erase(exams.begin() + i);
        }
    }
    timetable = Timetable();
}

void Database::registerStudent(const string& courseCode, const string& studentId)
{
    string cleanCode = trim(courseCode);
    string cleanId = trim(studentId);
    int courseIndex = indexOfCourse(cleanCode);
    if (courseIndex == -1) {
        throw runtime_error("Course " + cleanCode + " was not found.");
    }
    if (indexOfStudent(cleanId) == -1) {
        throw runtime_error("Student " + cleanId + " was not found.");
    }
    if (courses[courseIndex].hasStudent(cleanId)) {
        throw runtime_error("Student " + cleanId + " is already registered in " + cleanCode + ".");
    }
    courses[courseIndex].addStudent(cleanId);
    timetable = Timetable();
}

void Database::unregisterStudent(const string& courseCode, const string& studentId)
{
    string cleanCode = trim(courseCode);
    string cleanId = trim(studentId);
    int courseIndex = indexOfCourse(cleanCode);
    if (courseIndex == -1) {
        throw runtime_error("Course " + cleanCode + " was not found.");
    }
    if (!courses[courseIndex].hasStudent(cleanId)) {
        throw runtime_error("Student " + cleanId + " is not registered in " + cleanCode + ".");
    }
    courses[courseIndex].removeStudent(cleanId);
    timetable = Timetable();
}

const vector<Course>& Database::getCourses() const
{
    return courses;
}

const Course* Database::findCourse(const string& code) const
{
    int index = indexOfCourse(trim(code));
    if (index == -1) {
        return nullptr;
    }
    return &courses[index];
}

// ---------------------------------------------------------------- Exams

void Database::addExam(const string& id, const string& courseCode, const string& actualTime)
{
    string cleanId = trim(id);
    string cleanCourse = trim(courseCode);
    if (cleanId.empty()) {
        throw runtime_error("Exam ID must not be empty.");
    }
    if (indexOfExam(cleanId) != -1) {
        throw runtime_error("An exam with ID " + cleanId + " already exists.");
    }
    if (indexOfCourse(cleanCourse) == -1) {
        throw runtime_error("Course " + cleanCourse + " was not found.");
    }
    exams.push_back(Exam(cleanId, cleanCourse, trim(actualTime)));
    timetable = Timetable();
}

void Database::updateExam(const string& id, const string& newCourseCode, const string& newActualTime)
{
    string cleanId = trim(id);
    int index = indexOfExam(cleanId);
    if (index == -1) {
        throw runtime_error("Exam " + cleanId + " was not found.");
    }
    string cleanCourse = trim(newCourseCode);
    if (indexOfCourse(cleanCourse) == -1) {
        throw runtime_error("Course " + cleanCourse + " was not found.");
    }

    // Changing only the actual (real) time does not change any conflict, so the timetable stays valid.
    if (exams[index].getCourseCode() != cleanCourse) {
        exams[index].setCourseCode(cleanCourse);
        timetable = Timetable();
    }
    exams[index].setActualTime(trim(newActualTime));
}

void Database::deleteExam(const string& id)
{
    string cleanId = trim(id);
    int index = indexOfExam(cleanId);
    if (index == -1) {
        throw runtime_error("Exam " + cleanId + " was not found.");
    }
    exams.erase(exams.begin() + index);
    timetable = Timetable();
}

const vector<Exam>& Database::getExams() const
{
    return exams;
}

const Exam* Database::findExam(const string& id) const
{
    int index = indexOfExam(trim(id));
    if (index == -1) {
        return nullptr;
    }
    return &exams[index];
}

// ---------------------------------------------------------------- Timetable

const Timetable& Database::getTimetable() const
{
    return timetable;
}

void Database::setTimetable(const Timetable& newTimetable)
{
    timetable = newTimetable;
}

// ---------------------------------------------------------------- Lookup helpers

int Database::indexOfStudent(const string& id) const
{
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Database::indexOfCourse(const string& code) const
{
    for (size_t i = 0; i < courses.size(); i++) {
        if (courses[i].getCode() == code) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int Database::indexOfExam(const string& id) const
{
    for (size_t i = 0; i < exams.size(); i++) {
        if (exams[i].getId() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// ---------------------------------------------------------------- JSON files
//
// students.json  : [ {"id": "S1", "name": "Alice"}, ... ]
// courses.json   : [ {"code": "COE423", "name": "Computer Architecture", "students": ["S1", ...]}, ... ]
// exams.json     : [ {"id": "E1", "course": "COE423", "actualTime": "2026-12-15 14:45-16:45"}, ... ]
// timetable.json : { "ordering": ..., "groupStudents": [...], "processingOrder": [...],
//                    "examSlots": {"E1": 1, ...}, "slotCount": 3 }

static json readJsonFile(const string& path, const json& valueIfMissing)
{
    ifstream file(path);
    if (!file) {
        return valueIfMissing;
    }
    try {
        return json::parse(file);
    } catch (const json::exception& error) {
        throw runtime_error("Could not read " + path + ": " + error.what());
    }
}

static void writeJsonFile(const string& path, const json& content)
{
    ofstream file(path);
    if (!file) {
        throw runtime_error("Could not write " + path);
    }
    file << content.dump(4) << endl;
}

void Database::load()
{
    students.clear();
    courses.clear();
    exams.clear();
    timetable = Timetable();

    try {
        for (const json& item : readJsonFile(dataFolder + "/students.json", json::array())) {
            students.push_back(Student(item.at("id").get<string>(), item.at("name").get<string>()));
        }

        for (const json& item : readJsonFile(dataFolder + "/courses.json", json::array())) {
            Course course(item.at("code").get<string>(), item.at("name").get<string>());
            for (const json& studentId : item.at("students")) {
                course.addStudent(studentId.get<string>());
            }
            courses.push_back(course);
        }

        for (const json& item : readJsonFile(dataFolder + "/exams.json", json::array())) {
            exams.push_back(Exam(item.at("id").get<string>(),
                                 item.at("course").get<string>(),
                                 item.value("actualTime", "")));
        }

        json timetableJson = readJsonFile(dataFolder + "/timetable.json", json::object());
        if (!timetableJson.empty()) {
            timetable.orderingName = timetableJson.at("ordering").get<string>();
            timetable.groupStudentIds = timetableJson.at("groupStudents").get<vector<string>>();
            timetable.processingOrder = timetableJson.at("processingOrder").get<vector<string>>();
            timetable.examSlots = timetableJson.at("examSlots").get<map<string, int>>();
            timetable.slotCount = timetableJson.at("slotCount").get<int>();
        }
    } catch (const json::exception& error) {
        throw runtime_error(string("A JSON data file has a wrong format: ") + error.what());
    }
}

void Database::save() const
{
    filesystem::create_directories(dataFolder);

    json studentsJson = json::array();
    for (const Student& student : students) {
        studentsJson.push_back({{"id", student.getId()}, {"name", student.getName()}});
    }

    json coursesJson = json::array();
    for (const Course& course : courses) {
        coursesJson.push_back({{"code", course.getCode()},
                               {"name", course.getName()},
                               {"students", course.getStudentIds()}});
    }

    json examsJson = json::array();
    for (const Exam& exam : exams) {
        examsJson.push_back({{"id", exam.getId()},
                             {"course", exam.getCourseCode()},
                             {"actualTime", exam.getActualTime()}});
    }

    json timetableJson = json::object();
    if (!timetable.isEmpty()) {
        timetableJson["ordering"] = timetable.orderingName;
        timetableJson["groupStudents"] = timetable.groupStudentIds;
        timetableJson["processingOrder"] = timetable.processingOrder;
        timetableJson["examSlots"] = timetable.examSlots;
        timetableJson["slotCount"] = timetable.slotCount;
    }

    writeJsonFile(dataFolder + "/students.json", studentsJson);
    writeJsonFile(dataFolder + "/courses.json", coursesJson);
    writeJsonFile(dataFolder + "/exams.json", examsJson);
    writeJsonFile(dataFolder + "/timetable.json", timetableJson);
}
