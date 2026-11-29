
#ifndef PASSENGER_H
#define PASSENGER_H

#include<iostream>
#include <string>
using namespace std;

class Passenger {
private:
    int passengerId;
    string name;
    int age;
    string gender;
    string phone;

public:
    Passenger() {}

    Passenger(int passengerId, string name, int age,
              string gender, string phone) {

        this->passengerId = passengerId;
        this->name = name;
        this->age = age;
        this->gender = gender;
        this->phone = phone;
    }

    int getPassengerId() const {
        return passengerId;
    }

    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    string getGender() const {
        return gender;
    }

    string getPhone() const {
        return phone;
    }

    void displayPassenger() const {
        cout << "Passenger ID: " << passengerId << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Gender: " << gender << endl;
        cout << "Phone: " << phone << endl;
    }
};

#endif
