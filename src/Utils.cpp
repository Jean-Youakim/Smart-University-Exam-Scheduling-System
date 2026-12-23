#include "Utils.h"

using namespace std;

string trim(const string& text)
{
    const string whitespace = " \t\r\n";
    size_t start = text.find_first_not_of(whitespace);
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

vector<string> splitList(const string& text)
{
    vector<string> items;
    string current;

    for (char character : text) {
        if (character == ',' || character == ' ' || character == '\t') {
            if (!current.empty()) {
                items.push_back(current);
                current.clear();
            }
        } else {
            current += character;
        }
    }
    if (!current.empty()) {
        items.push_back(current);
    }
    return items;
}

string joinList(const vector<string>& items, const string& separator)
{
    string result;
    for (size_t i = 0; i < items.size(); i++) {
        if (i > 0) {
            result += separator;
        }
        result += items[i];
    }
    return result;
}
