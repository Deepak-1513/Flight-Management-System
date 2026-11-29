
#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "../models/Passenger.h"
#include "../models/Ticket.h"
#include "FlightGraph.h"
#include "FileHandler.h"

using namespace std;

class Booking {

private:

    FlightGraph& graph;

    static int generatePassengerId() {

        vector<Passenger> passengers =
            FileHandler::loadPassengers();

        int maxId = 0;

        for (const Passenger& p : passengers) {
            if (p.getPassengerId() > maxId) {
                maxId = p.getPassengerId();
            }
        }

        return maxId + 1;
    }

    static int generateTicketId() {

        vector<Ticket> tickets =
            FileHandler::loadTickets();

        int maxId = 1000;

        for (const Ticket& t : tickets) {
            if (t.getTicketId() > maxId) {
                maxId = t.getTicketId();
            }
        }

        return maxId + 1;
    }

public:

    Booking(FlightGraph& graph) : graph(graph) {}

    // Book flight
    bool bookFlight(
        const string& source,
        const string& destination,
        const string& name,
        int age,
        const string& gender,
        const string& phone
    ) {

        // Validate passenger details
        if (name.empty() || age <= 0 ||
            phone.empty() || gender.empty()) {

            cout << "Invalid passenger details!\n";
            return false;
        }

        // Calculate minimum fare
        double fare =
            graph.getMinimumFare(source, destination);

        if (fare == numeric_limits<double>::infinity()) {

            cout << "No available route between these cities!\n";
            return false;
        }

        // Reconstruct optimal itinerary
        vector<string> route =
            graph.reconstructPath(source, destination);

        if (route.empty()) {
            cout << "Unable to reconstruct route!\n";
            return false;
        }

        // Generate passenger ID
        int passengerId = generatePassengerId();

        // Create passenger
        Passenger passenger(
            passengerId,
            name,
            age,
            gender,
            phone
        );

        // Save passenger details
        FileHandler::savePassenger(passenger);

        // Generate ticket ID
        int ticketId = generateTicketId();

        // Create ticket
        Ticket ticket(
            ticketId,
            passengerId,
            route,
            fare
        );

        // Save ticket permanently
        FileHandler::saveTicket(ticket);

        // Display generated ticket
        cout << "\nBooking successful!\n";

        ticket.displayTicket();

        return true;
    }
};

#endif
