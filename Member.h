#ifndef MEMBER_H
#define MEMBER_H

#include <string>
#include <vector>

using namespace std;

class Member {
private:
    string memberID;
    string name;
    vector<string> borrowedBooks;

public:
    Member();
};

#endif
