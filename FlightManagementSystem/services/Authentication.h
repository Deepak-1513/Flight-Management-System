
#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <iostream>
#include <string>

#include "../models/User.h"
#include "FileHandler.h"

using namespace std;

class Authentication {

public:

    // User Registration
    static bool registerUser(string username, string password) {

        // Check if username already exists
        vector<User> users = FileHandler::loadUsers();

        for (const User& user : users) {

            if (user.getUsername() == username) {
                cout << "Username already exists!\n";
                return false;
            }
        }

        // Create new user
        User newUser(username, password);

        // Save user in file
        FileHandler::saveUser(newUser);

        cout << "Registration successful!\n";

        return true;
    }

    // User Login
    static bool loginUser(string username, string password) {

        vector<User> users = FileHandler::loadUsers();

        for (const User& user : users) {

            if (user.getUsername() == username &&
                user.getPassword() == password) {

                cout << "Login successful!\n";
                return true;
            }
        }

        cout << "Invalid username or password!\n";

        return false;
    }
};

#endif
