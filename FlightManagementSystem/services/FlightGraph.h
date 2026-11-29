
#ifndef FLIGHT_GRAPH_H
#define FLIGHT_GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>

#include "../models/Flight.h"

using namespace std;

class FlightGraph {

private:

    static const int N = 15;

    vector<string> cities = {
        "Delhi",
        "Mumbai",
        "Bangalore",
        "Chennai",
        "Kolkata",
        "Hyderabad",
        "Pune",
        "Jaipur",
        "Lucknow",
        "Ahmedabad",
        "Kochi",
        "Bhopal",
        "Patna",
        "Chandigarh",
        "Goa"
    };

    const double INF = numeric_limits<double>::infinity();

    // Direct flight fare matrix
    vector<vector<double>> directFare;

    // Minimum fare matrix
    vector<vector<double>> dist;

    // Next city matrix for route reconstruction
    vector<vector<int>> next;

    // Find city index
    int getCityIndex(const string& city) const {

        for (int i = 0; i < N; i++) {

            if (cities[i] == city) {
                return i;
            }
        }

        return -1;
    }

public:

    // Constructor
    FlightGraph() {

        directFare.assign(N, vector<double>(N, INF));

        dist.assign(N, vector<double>(N, INF));

        next.assign(N, vector<int>(N, -1));

        for (int i = 0; i < N; i++) {

            directFare[i][i] = 0;
            dist[i][i] = 0;
            next[i][i] = i;
        }
    }

    // Add direct flight
    bool addFlight(const Flight& flight) {

        int u = getCityIndex(flight.getSource());

        int v = getCityIndex(flight.getDestination());

        if (u == -1 || v == -1 || u == v ||
            flight.getFare() <= 0) {

            return false;
        }

        // Keep the cheapest direct flight
        if (flight.getFare() < directFare[u][v]) {

            directFare[u][v] = flight.getFare();

            dist[u][v] = flight.getFare();

            next[u][v] = v;
        }

        return true;
    }

    // Floyd-Warshall Algorithm
    void floydWarshall() {

        dist = directFare;

        for (int i = 0; i < N; i++) {

            for (int j = 0; j < N; j++) {

                if (i != j && directFare[i][j] != INF) {
                    next[i][j] = j;
                }
                else if (i != j) {
                    next[i][j] = -1;
                }
            }
        }

        for (int k = 0; k < N; k++) {

            for (int i = 0; i < N; i++) {

                for (int j = 0; j < N; j++) {

                    if (dist[i][k] != INF &&
                        dist[k][j] != INF) {

                        double newFare =
                            dist[i][k] + dist[k][j];

                        if (newFare < dist[i][j]) {

                            dist[i][j] = newFare;

                            next[i][j] = next[i][k];
                        }
                    }
                }
            }
        }
    }

    // Get minimum fare
    double getMinimumFare(
        const string& source,
        const string& destination
    ) const {

        int u = getCityIndex(source);

        int v = getCityIndex(destination);

        if (u == -1 || v == -1) {
            return INF;
        }

        return dist[u][v];
    }

    // Reconstruct optimal route
    vector<string> reconstructPath(
        const string& source,
        const string& destination
    ) const {

        vector<string> path;

        int u = getCityIndex(source);

        int v = getCityIndex(destination);

        if (u == -1 || v == -1 || next[u][v] == -1) {
            return path;
        }

        int current = u;

        path.push_back(cities[current]);

        while (current != v) {

            current = next[current][v];

            if (current == -1) {
                path.clear();
                return path;
            }

            path.push_back(cities[current]);
        }

        return path;
    }

string getCityByIndex(int index) const {

    if (index < 1 || index > N) {
        return "";
    }

    return cities[index - 1];
}

    // Compare direct and connecting flights
    void compareRoutes(
        const string& source,
        const string& destination
    ) const {

        int u = getCityIndex(source);

        int v = getCityIndex(destination);

        if (u == -1 || v == -1 || u == v) {

            cout << "Invalid source or destination!\n";
            return;
        }

        double direct = directFare[u][v];

        double minimum = dist[u][v];

        cout << "\n===== ROUTE COMPARISON =====\n";

        cout << "Source: " << source << endl;

        cout << "Destination: " << destination << endl;

        if (direct == INF) {
            cout << "Direct flight: Not available\n";
        }
        else {
            cout << "Direct flight fare: Rs. "
                 << direct << endl;
        }

        if (minimum == INF) {

            cout << "No available route!\n";
            return;
        }

        vector<string> path =
            reconstructPath(source, destination);

        cout << "Minimum fare: Rs. " << minimum << endl;

        cout << "Optimal itinerary: ";

        for (int i = 0; i < path.size(); i++) {

            cout << path[i];

            if (i != path.size() - 1) {
                cout << " -> ";
            }
        }

        cout << endl;

        if (path.size() == 2) {

            cout << "Optimal option: Direct flight\n";
        }
        else {

            cout << "Optimal option: Connecting flight\n";

            cout << "Layovers: ";

            for (int i = 1; i < path.size() - 1; i++) {

                cout << path[i];

                if (i != path.size() - 2) {
                    cout << ", ";
                }
            }

            cout << endl;
        }

        if (direct != INF && path.size() > 2) {

            cout << "Savings compared to direct flight: Rs. "
                 << direct - minimum << endl;
        }

        cout << "============================\n";
    }

    // Display all 15 cities
    void displayCities() const {

        cout << "\n===== AVAILABLE CITIES =====\n";

        for (int i = 0; i < N; i++) {

            cout << i + 1 << ". " << cities[i] << endl;
        }
    }
};

#endif
