# Flight Reservation System (C++)

A console-based flight reservation and seating management system developed in C++ for a Data Structures assignment.

## Features

- Array-based reservation system
- Linked list-based reservation system
- Passenger manifest display
- Seat lookup by passenger ID
- Reservation creation and cancellation
- Passenger sorting by ID
- Passenger filtering by class
- Performance comparison between array and linked list implementations

## Data Structures Used

- Static arrays
- Singly linked list

## Project Structure

- `main.cpp` - program entry point
- `Menu.cpp` / `Menu.hpp` - menu display and navigation
- `Driver.cpp` / `Driver.hpp` - system flow control
- `ArraySystem.cpp` / `ArraySystem.hpp` - array-based implementation
- `LinkedListSystem.cpp` / `LinkedListSystem.hpp` - linked list implementation
- `performance.cpp` / `performance.hpp` - performance comparison logic
- `Constants.hpp` - system constants

## How to Compile

```powershell
g++ -g main.cpp Menu.cpp Driver.cpp ArraySystem.cpp LinkedListSystem.cpp performance.cpp -o FlightReservationSystem.exe
```

## How to Run

```powershell
.\FlightReservationSystem.exe
