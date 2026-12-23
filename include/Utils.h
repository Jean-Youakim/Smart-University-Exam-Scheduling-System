#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

using namespace std;

// Removes spaces and tabs from the beginning and the end of the text.
string trim(const string& text);

// Splits a list such as "E1, E2 E3" into {"E1", "E2", "E3"}.
// Both commas and spaces are accepted as separators.
vector<string> splitList(const string& text);

// Joins {"A", "B", "C"} into "A, B, C" (separator is configurable).
string joinList(const vector<string>& items, const string& separator = ", ");

#endif
