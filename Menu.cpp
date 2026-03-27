#include <iostream>
#include "Menu.hpp"
using namespace std;

int showMainMenu() {
    int choice;
    cout << "\n=====================================================\n";
    cout << "    FLIGHT RESERVATION & SEATING MANAGEMENT SYSTEM\n";
    cout << "=====================================================\n";
    cout << "1. Use Array-Based Implementation\n";
    cout << "2. Use Linked List-Based Implementation\n";
    cout << "3. Performance Metrics\n";
    cout << "4. Exit System\n";
    cout << "-----------------------------------------------------\n";
    cout << "Enter your choice (1-4): ";
    cin >> choice;
    return choice;
}

int showSystemMenu(const char* mode) {
    int choice;
    cout << "\n-----------------------------------------------------\n";
    cout << "   [SYSTEM MODE: " << mode << "]\n";
    cout << "-----------------------------------------------------\n";
    cout << "1. Display Seating Grid (Visual Chart)\n";
    cout << "2. Display Passenger Manifest (Full List)\n";
    cout << "3. Make Reservation (Insertion)\n";
    cout << "4. Seat Lookup (Search by Passenger ID)\n";
    cout << "5. Cancel Reservation (Deletion by ID)\n";
    cout << "6. Sort Passengers by ID\n";
    cout << "7. Filter Passengers by Class\n";
    cout << "8. Return to Main Menu\n";
    cout << "-----------------------------------------------------\n";
    cout << "Enter your choice (1-8): ";
    cin >> choice;
    return choice;
}
