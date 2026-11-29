
#include <iostream>
#include <string>
#include <vector>

#include "services/Authentication.h"
#include "services/FlightGraph.h"
#include "services/Booking.h"
#include "services/FileHandler.h"

using namespace std;

// Initialize predefined flight network
void initializeFlights() {

    vector<Flight> flights = FileHandler::loadFlights();

    // Initialize only if flights.txt is empty
    if (!flights.empty()) {
        return;
    }

    int id = 101;

    // Add bidirectional flight connections
    auto addConnection = [&](string source,
                             string destination,
                             double fare) {

        Flight forward(id++, source, destination, fare);
        Flight backward(id++, destination, source, fare);

        FileHandler::saveFlight(forward);
        FileHandler::saveFlight(backward);
    };

    // 15-city flight network
    addConnection("Delhi", "Mumbai", 3000);
    addConnection("Delhi", "Jaipur", 1500);
    addConnection("Delhi", "Lucknow", 2200);
    addConnection("Delhi", "Chandigarh", 1800);
    addConnection("Delhi", "Kolkata", 4000);
    addConnection("Delhi", "Bhopal", 2500);
    addConnection("Delhi", "Patna", 2800);
    addConnection("Delhi", "Ahmedabad", 3200);

    addConnection("Mumbai", "Pune", 1200);
    addConnection("Mumbai", "Goa", 2000);
    addConnection("Mumbai", "Bangalore", 3500);
    addConnection("Mumbai", "Hyderabad", 2800);

    addConnection("Bangalore", "Chennai", 1800);
    addConnection("Bangalore", "Kochi", 2200);
    addConnection("Kolkata", "Patna", 1600);

    addConnection("Jaipur", "Mumbai", 1000);
    addConnection("Lucknow", "Patna", 1300);
    addConnection("Hyderabad", "Chennai", 1700);
    addConnection("Pune", "Goa", 1400);
    addConnection("Ahmedabad", "Mumbai", 1900);
}

// User authentication
bool authenticate() {

    int choice;
    string username, password;

    cout << "\n===== FLIGHT MANAGEMENT SYSTEM =====\n";
    cout << "1. Register\n";
    cout << "2. Login\n";
    cout << "Enter choice: ";

    if (!(cin >> choice)) {
        cout << "Invalid input!\n";
        return false;
    }

    cin.ignore(10000, '\n');

    if (choice != 1 && choice != 2) {
        cout << "Invalid choice!\n";
        return false;
    }

    cout << "Enter username: ";
    getline(cin, username);

    cout << "Enter password: ";
    getline(cin, password);

    if (username.empty() || password.empty()) {
        cout << "Username and password cannot be empty!\n";
        return false;
    }

    if (choice == 1) {

        if (!Authentication::registerUser(username, password)) {
            return false;
        }

        return Authentication::loginUser(username, password);
    }

    return Authentication::loginUser(username, password);
}

int main() {

    // Step 1: Initialize flight data
    initializeFlights();

    // Step 2: Create flight graph
    FlightGraph graph;

    vector<Flight> flights = FileHandler::loadFlights();

    for (const Flight& flight : flights) {
        graph.addFlight(flight);
    }

    // Step 3: Calculate minimum fares
    graph.floydWarshall();

    // Step 4: Authenticate user
    if (!authenticate()) {
        cout << "Authentication failed. Exiting...\n";
        return 0;
    }

    // Step 5: Display available cities
    graph.displayCities();

    // Step 6: Select source and destination
    int sourceChoice, destinationChoice;

    cout << "\nEnter source city number: ";

    if (!(cin >> sourceChoice)) {
        cout << "Invalid source input!\n";
        return 0;
    }

    cout << "Enter destination city number: ";

    if (!(cin >> destinationChoice)) {
        cout << "Invalid destination input!\n";
        return 0;
    }

    cin.ignore(10000, '\n');

    // Convert city numbers into city names
    string source = graph.getCityByIndex(sourceChoice);

    string destination = graph.getCityByIndex(destinationChoice);

    // Step 7: Validate cities
    if (source.empty() || destination.empty()) {
        cout << "Invalid city selection!\n";
        return 0;
    }

    if (source == destination) {
        cout << "Source and destination cannot be the same!\n";
        return 0;
    }

    // Step 8: Check route availability
    double minimumFare =
        graph.getMinimumFare(source, destination);

    if (minimumFare == numeric_limits<double>::infinity()) {
        cout << "\nNo available route between "
             << source << " and " << destination << "!\n";

        return 0;
    }

    // Step 9: Compare direct and connecting flights
    graph.compareRoutes(source, destination);

    // Step 10: Ask for booking confirmation
    char choice;

    cout << "\nDo you want to book this itinerary? (y/n): ";

    cin >> choice;
    cin.ignore(10000, '\n');

    if (choice != 'y' && choice != 'Y') {
        cout << "\nBooking cancelled.\n";
        return 0;
    }

    // Step 11: Collect passenger details
    string name, gender, phone;
    int age;

    cout << "\nEnter passenger name: ";
    getline(cin, name);

    cout << "Enter age: ";

    if (!(cin >> age)) {
        cout << "Invalid age!\n";
        return 0;
    }

    cin.ignore(10000, '\n');

    cout << "Enter gender: ";
    getline(cin, gender);

    cout << "Enter phone number: ";
    getline(cin, phone);

    // Step 12: Create booking object
    Booking booking(graph);

    // Step 13: Book optimal itinerary
    booking.bookFlight(
        source,
        destination,
        name,
        age,
        gender,
        phone
    );

    cout << "\nThank you for using Flight Management System!\n";

    return 0;
}
