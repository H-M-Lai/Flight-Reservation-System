#ifndef ARRAY_SYSTEM_HPP
#define ARRAY_SYSTEM_HPP

// Array-based function prototypes
void initArraySystem();
void loadArrayData(const char* filename);
void displayArraySeating();
void displayArrayManifest();
void arrayMakeReservation();
void arraySeatLookup();
void arrayCancelReservation();
void arraySortByPassengerID();
void arrayFilterByClass();

// Performance testing functions
int getArrayPassengerCount();
long arraySortByPassengerIDWithCounter();
long arraySearchWithCounter(int searchID, bool& found);
long arrayFilterWithCounter(const char* searchClass);
long arrayDisplayWithCounter();

#endif