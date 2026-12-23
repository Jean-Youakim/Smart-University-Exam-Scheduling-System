#include "Student.h"

using namespace std;

Student::Student(const string& id, const string& name)
    : id(id), name(name)
{
}

string Student::getId() const
{
    return id;
}

string Student::getName() const
{
    return name;
}

void Student::setName(const string& newName)
{
    name = newName;
}
