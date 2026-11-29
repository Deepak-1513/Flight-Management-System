
#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

#include "../models/User.h"
#include "../models/Flight.h"
#include "../models/Passenger.h"
#include "../models/Ticket.h"

using namespace std;

class FileHandler {
public:

    // Save User
    static void saveUser(const User& user) {
        ofstream file("data/users.txt", ios::app);

        if (file.is_open()) {
            file << user.getUsername() << "|"
                 << user.getPassword() << "\n";

            file.close();
        }
    }

    // Load Users
    static vector<User> loadUsers() {
        vector<User> users;
        ifstream file("data/users.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string username, password;

            getline(ss, username, '|');
            getline(ss, password, '|');

            if (!username.empty()) {
                users.push_back(User(username, password));
            }
        }

        file.close();
        return users;
    }

    // Save Flight
    static void saveFlight(const Flight& flight) {
        ofstream file("data/flights.txt", ios::app);

        if (file.is_open()) {
            file << flight.getFlightId() << "|"
                 << flight.getSource() << "|"
                 << flight.getDestination() << "|"
                 << flight.getFare() << "\n";

            file.close();
        }
    }

    // Load Flights
    static vector<Flight> loadFlights() {
        vector<Flight> flights;
        ifstream file("data/flights.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string id, source, destination, fare;

            getline(ss, id, '|');
            getline(ss, source, '|');
            getline(ss, destination, '|');
            getline(ss, fare, '|');

            if (!id.empty() && !fare.empty()) {
                flights.push_back(
                    Flight(stoi(id), source,
                           destination, stod(fare))
                );
            }
        }

        file.close();
        return flights;
    }

    // Save Passenger
    static void savePassenger(const Passenger& passenger) {
        ofstream file("data/passengers.txt", ios::app);

        if (file.is_open()) {
            file << passenger.getPassengerId() << "|"
                 << passenger.getName() << "|"
                 << passenger.getAge() << "|"
                 << passenger.getGender() << "|"
                 << passenger.getPhone() << "\n";

            file.close();
        }
    }

    // Load Passengers
    static vector<Passenger> loadPassengers() {
        vector<Passenger> passengers;
        ifstream file("data/passengers.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string id, name, age, gender, phone;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, age, '|');
            getline(ss, gender, '|');
            getline(ss, phone, '|');

            if (!id.empty() && !age.empty()) {
                passengers.push_back(
                    Passenger(stoi(id), name, stoi(age),
                              gender, phone)
                );
            }
        }

        file.close();
        return passengers;
    }

    // Save Ticket
    static void saveTicket(const Ticket& ticket) {
        ofstream file("data/tickets.txt", ios::app);

        if (file.is_open()) {
            file << ticket.getTicketId() << "|"
                 << ticket.getPassengerId() << "|";

            vector<string> route = ticket.getItinerary();

            for (int i = 0; i < route.size(); i++) {
                file << route[i];

                if (i != route.size() - 1) {
                    file << ",";
                }
            }

            file << "|" << ticket.getTotalFare() << "\n";

            file.close();
        }
    }

    // Load Tickets
    static vector<Ticket> loadTickets() {
        vector<Ticket> tickets;
        ifstream file("data/tickets.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string id, passengerId, routeData, fare;

            getline(ss, id, '|');
            getline(ss, passengerId, '|');
            getline(ss, routeData, '|');
            getline(ss, fare, '|');

            if (!id.empty() && !passengerId.empty()
                && !fare.empty()) {

                vector<string> route;
                stringstream routeStream(routeData);
                string city;

                while (getline(routeStream, city, ',')) {
                    route.push_back(city);
                }

                tickets.push_back(
                    Ticket(stoi(id), stoi(passengerId),
                           route, stod(fare))
                );
            }
        }

        file.close();
        return tickets;
    }
};

#endif
