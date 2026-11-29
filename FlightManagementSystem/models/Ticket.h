
#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Ticket {
private:
    int ticketId;
    int passengerId;
    vector<string> itinerary;
    double totalFare;

public:
    Ticket() {}

    Ticket(int ticketId, int passengerId,
           vector<string> itinerary, double totalFare) {

        this->ticketId = ticketId;
        this->passengerId = passengerId;
        this->itinerary = itinerary;
        this->totalFare = totalFare;
    }

    int getTicketId() const {
        return ticketId;
    }

    int getPassengerId() const {
        return passengerId;
    }

    vector<string> getItinerary() const {
        return itinerary;
    }

    double getTotalFare() const {
        return totalFare;
    }

    void displayTicket() const {
        cout << "\n===== E-TICKET =====\n";

        cout << "Ticket ID: " << ticketId << endl;
        cout << "Passenger ID: " << passengerId << endl;

        cout << "Itinerary: ";

        for (int i = 0; i < itinerary.size(); i++) {
            cout << itinerary[i];

            if (i != itinerary.size() - 1) {
                cout << " -> ";
            }
        }

        cout << endl;
        cout << "Total Fare: Rs. " << totalFare << endl;

        cout << "====================\n";
    }
};

#endif
