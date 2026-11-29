
#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
private:
    string username;
    string password;

public:
    User() {}

    User(string username, string password) {
        this->username = username;
        this->password = password;
    }

    string getUsername() const {
        return username;
    }

    string getPassword() const {
        return password;
    }
};

#endif
