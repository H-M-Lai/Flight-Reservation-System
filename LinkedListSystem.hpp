#ifndef LINKED_LIST_SYSTEM_HPP
#define LINKED_LIST_SYSTEM_HPP

// Data node used by the linked-list system.
struct PassengerNode {
    int passengerID;        // Unique passenger ID
    int flightID;           // Assigned flight number (0-based)
    int seatRow;            // Seat row (1-30)
    int seatCol;            // Seat column (0-5 for A-F)
    char name[50];          // Passenger name
    char classType[20];     // "First", "Business", or "Economy"
    PassengerNode* next;    // Next node in the list
};

// Core linked-list operations.
void loadLinkedListData(const char* filename);

void displayLinkedListSeating();

void displayLinkedListManifest();

void listMakeReservation();

void listSeatLookup();

void listCancelReservation();

void listSortByPassengerID();

void listFilterByClass();

int getListPassengerCount();

long listSortByPassengerIDWithCounter();

long listSearchWithCounter(int searchID, bool& found);

long listFilterWithCounter(const char* searchClass);

long listDisplayWithCounter();

#endif // LINKED_LIST_SYSTEM_HPP
