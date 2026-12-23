#include "Exam.h"

using namespace std;

Exam::Exam(const string& id, const string& courseCode, const string& actualTime)
    : id(id), courseCode(courseCode), actualTime(actualTime)
{
}

string Exam::getId() const
{
    return id;
}

string Exam::getCourseCode() const
{
    return courseCode;
}

void Exam::setCourseCode(const string& newCourseCode)
{
    courseCode = newCourseCode;
}

string Exam::getActualTime() const
{
    return actualTime;
}

void Exam::setActualTime(const string& newActualTime)
{
    actualTime = newActualTime;
}
