#ifndef STUDENT_H
#define STUDENT_H

#include <string>

using namespace std;

class Student {
public:
    Student(const string& id, const string& name);

    string getId() const;
    string getName() const;
    void setName(const string& newName);

private:
    string id;
    string name;
};

#endif
