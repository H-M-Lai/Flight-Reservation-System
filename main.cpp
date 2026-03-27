#include <iostream>
#include <chrono>
#include <iomanip>
#include "Menu.hpp"
#include "Driver.hpp"
#include "ArraySystem.hpp"
#include "LinkedListSystem.hpp"
#include "performance.hpp"
using namespace std;

int main() {
    // Load dataset once
    loadArrayData("flight_passenger_data.csv");
    loadLinkedListData("flight_passenger_data.csv");

    int choice;
    bool exitSystem = false;

    while (!exitSystem) {
        choice = showMainMenu();

        switch (choice) {
            case 1:
                runArraySystem();
                break;
            case 2:
                runLinkedListSystem();
                break;
            case 3:
                performanceMenu();
                break;
            case 4:
                cout << "Exiting system. Goodbye!\n";
                exitSystem = true;
                break;
            default:
                cout << "Invalid choice.\n";
        }
    }
    return 0;
}