
#ifndef FLIGHT_H
#define FLIGHT_H

#include <iostream>
#include <string>
using namespace std;

class Flight {
private:
    int flightId;
    string source;
    string destination;
    double fare;

public:
    Flight() {}

    Flight(int flightId, string source,
           string destination, double fare) {

        this->flightId = flightId;
        this->source = source;
        this->destination = destination;
        this->fare = fare;
    }

    int getFlightId() const {
        return flightId;
    }

    string getSource() const {
        return source;
    }

    string getDestination() const {
        return destination;
    }

    double getFare() const {
        return fare;
    }

    void displayFlight() const {
        cout << "Flight ID: " << flightId << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << destination << endl;
        cout << "Fare: Rs. " << fare << endl;
    }
};

#endif
