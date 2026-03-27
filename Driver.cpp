#include <iostream>
#include "Driver.hpp"
#include "Menu.hpp"
#include "ArraySystem.hpp"
#include "LinkedListSystem.hpp"
using namespace std;


void runArraySystem() {
    int choice;
    do {
        choice = showSystemMenu("ARRAY-BASED");

        switch (choice) {
            case 1: 
                displayArraySeating(); 
                break;
            case 2: 
                displayArrayManifest(); 
                break;
            case 3: 
                arrayMakeReservation(); 
                break;
            case 4: 
                arraySeatLookup(); 
                break;
            case 5: 
                arrayCancelReservation(); 
                break;
            case 6: 
                arraySortByPassengerID(); 
                break;
            case 7: 
                arrayFilterByClass(); 
                break;
            case 8: 
                cout << "Returning to Main Menu...\n"; 
                break;
            default: 
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8); 
}

void runLinkedListSystem() {
    int choice;
    do {
        choice = showSystemMenu("LINKED LIST");

        switch (choice) {
            case 1: 
                displayLinkedListSeating(); 
                break;
            case 2: 
                displayLinkedListManifest(); 
                break;
            case 3: 
                listMakeReservation(); 
                break;
            case 4: 
                listSeatLookup(); 
                break;
            case 5: 
                listCancelReservation(); 
                break;
            case 6: 
                listSortByPassengerID(); 
                break;
            case 7: 
                listFilterByClass(); 
                break;
            case 8: 
                cout << "Returning to Main Menu...\n"; 
                break;
            default: 
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8); 
}
