#include "Course.h"

using namespace std;

Course::Course(const string& code, const string& name)
    : code(code), name(name)
{
}

string Course::getCode() const
{
    return code;
}

string Course::getName() const
{
    return name;
}

void Course::setName(const string& newName)
{
    name = newName;
}

const set<string>& Course::getStudentIds() const
{
    return studentIds;
}

bool Course::hasStudent(const string& studentId) const
{
    return studentIds.count(studentId) > 0;
}

void Course::addStudent(const string& studentId)
{
    studentIds.insert(studentId);
}

void Course::removeStudent(const string& studentId)
{
    studentIds.erase(studentId);
}
