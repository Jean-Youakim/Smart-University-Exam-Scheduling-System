#ifndef COURSE_H
#define COURSE_H

#include <set>
#include <string>

using namespace std;

// A course also stores its registrations: the IDs of the students taking it.
class Course {
public:
    Course(const string& code, const string& name);

    string getCode() const;
    string getName() const;
    void setName(const string& newName);

    const set<string>& getStudentIds() const;
    bool hasStudent(const string& studentId) const;
    void addStudent(const string& studentId);
    void removeStudent(const string& studentId);

private:
    string code;
    string name;
    set<string> studentIds;
};

#endif
