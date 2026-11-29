# Flight-Management-System

# Flight Management System

A modular and console-based Flight Management System developed using **C++ and Object-Oriented Programming (OOP)**. The application manages user authentication, flight booking, passenger details, and persistent e-ticket generation while optimizing travel itineraries using the **Floyd–Warshall graph algorithm**.

## Features

- **User Authentication:** User registration and login with file-based credential storage.
- **Flight Management:** Predefined flight connections across 15 major Indian cities.
- **Flight Booking:** Book flights by selecting source and destination cities.
- **Passenger Management:** Store passenger details associated with bookings.
- **Minimum Fare Calculation:** Calculate the cheapest available itinerary using Floyd–Warshall.
- **Direct vs Connecting Flights:** Compare direct flight fares with connecting routes.
- **Optimal Route Reconstruction:** Reconstruct the cheapest route, including intermediate layover cities.
- **E-Ticket Generation:** Generate unique ticket IDs and save booking details permanently.
- **File Handling:** Persist and retrieve user, flight, passenger, and ticket records using C++ File I/O.

## Technology Stack

- **Language:** C++17
- **Programming Concepts:** Object-Oriented Programming
- **Data Structures:** Weighted Graph, Vectors, Matrices
- **Algorithm:** Floyd–Warshall
- **File Handling:** `ifstream`, `ofstream`, `fstream`

## Cities Covered

The flight network includes 15 major Indian cities:

1. Delhi
2. Mumbai
3. Bangalore
4. Chennai
5. Kolkata
6. Hyderabad
7. Pune
8. Jaipur
9. Lucknow
10. Ahmedabad
11. Kochi
12. Bhopal
13. Patna
14. Chandigarh
15. Goa

## Project Structure

```text
FlightManagementSystem/
│
├── main.cpp
│
├── models/
│   ├── User.h
│   ├── Flight.h
│   ├── Passenger.h
│   └── Ticket.h
│
├── services/
│   ├── Authentication.h
│   ├── FlightGraph.h
│   ├── Booking.h
│   └── FileHandler.h
│
└── data/
    ├── users.txt
    ├── flights.txt
    ├── passengers.txt
    └── tickets.txt
```

## Graph Algorithm

The system represents flight connections as a weighted graph, where:

- Vertices represent cities.
- Edges represent direct flight connections.
- Edge weights represent flight fares.

The Floyd–Warshall algorithm calculates the minimum fare between all pairs of cities.

Two matrices are maintained:

- `dist[][]`: Stores minimum fares between cities.
- `next[][]`: Stores the next city for optimal route reconstruction.

The system compares direct flight fares against connecting routes and displays the cheapest available itinerary.

**Time Complexity:** O(V³)  
**Space Complexity:** O(V²)

Where V represents the number of cities (15).

## File Storage

The application uses text files for persistent data storage:

| File | Stored Information |
|---|---|
| `users.txt` | User credentials |
| `flights.txt` | Flight IDs, source, destination and fares |
| `passengers.txt` | Passenger details |
| `tickets.txt` | Ticket ID, passenger ID, itinerary and fare |

## How to Run

### Prerequisites

- C++ compiler (G++ supporting C++17)
- VS Code or any C++ IDE

### Compilation

Open the terminal in the project root directory and execute:

```bash
g++ -std=c++17 main.cpp -o main
```

### Execution

**Windows:**

```bash
.\main.exe
```

**Linux/macOS:**

```bash
./main
```

## Application Workflow

1. Register a new user or log in.
2. View the available 15 cities.
3. Select source and destination cities.
4. Compare direct and connecting flight fares.
5. View the minimum-fare itinerary and layover cities.
6. Enter passenger details to book the selected itinerary.
7. Generate and save the e-ticket.
8. Retrieve persistent records from the data files.

## Author

**Deepak Kumar**

Developed as a C++ project demonstrating Object-Oriented Programming, Graph Algorithms, and File Handling.
