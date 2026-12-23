#ifndef EXAM_H
#define EXAM_H

#include <string>

using namespace std;

class Exam {
public:
    Exam(const string& id, const string& courseCode, const string& actualTime);

    string getId() const;
    string getCourseCode() const;
    void setCourseCode(const string& newCourseCode);

    // Date/time of this exam in the university's real schedule (for example "2026-12-15 14:45-16:45").
    // It is optional (empty when unknown) and is only used to compare with our generated timetable.
    string getActualTime() const;
    void setActualTime(const string& newActualTime);

private:
    string id;
    string courseCode;
    string actualTime;
};

#endif
