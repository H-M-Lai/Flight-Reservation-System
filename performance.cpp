#include "performance.hpp"
#include "Constants.hpp"
#include "ArraySystem.hpp"
#include "LinkedListSystem.hpp"
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

PerformanceMetrics arrayPerformance;
PerformanceMetrics listPerformance;

// Timer class implementation
void Timer::start() {
    startTime = chrono::high_resolution_clock::now();
}

double Timer::stop() {
    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = endTime - startTime;
    return duration.count();
}

// Memory calculation functions
long calculateArrayMemory(int numberOfPassengers) {
    long idMemory = numberOfPassengers * sizeof(int);
    long flightMemory = numberOfPassengers * sizeof(int);
    long rowMemory = numberOfPassengers * sizeof(int);
    long colMemory = numberOfPassengers * sizeof(int);
    long nameMemory = numberOfPassengers * MAX_NAME_LENGTH;
    long classMemory = numberOfPassengers * MAX_CLASS_LENGTH;
    long seatGridMemory = MAX_PLANES * MAX_ROWS * MAX_COLS * sizeof(bool);

    long totalBytes = idMemory + flightMemory + rowMemory + colMemory +
                      nameMemory + classMemory + seatGridMemory;

    return totalBytes / 1024;
}

long calculateListMemory(int numberOfPassengers) {
    long bytesPerNode = (4 * sizeof(int)) + MAX_NAME_LENGTH + MAX_CLASS_LENGTH + 8;
    long listMemory = numberOfPassengers * bytesPerNode;
    long seatGridMemory = MAX_PLANES * MAX_ROWS * MAX_COLS * sizeof(bool);
    long totalBytes = listMemory + seatGridMemory;

    return totalBytes / 1024;
}

// Display performance metrics table
void displayOperationMetrics(const string& operation) {
    cout << "\n";
    cout << "+----------------------------------------------------------------------+\n";
    cout << "|                    PERFORMANCE METRICS                               |\n";
    cout << "+----------------------------------------------------------------------+\n";
    cout << "| Operation        | " << left << setw(50) << operation << " |\n";
    cout << "+------------------+---------------------------------------------------+\n";
    cout << "| Execution Time   | Array: " << setw(10) << fixed << setprecision(2)
         << arrayPerformance.timeInMs << " ms  |  List: " << setw(10)
         << listPerformance.timeInMs << " ms |\n";
    cout << "+------------------+---------------------------------------------------+\n";
    cout << "| Transactions     | Array: " << setw(10) << arrayPerformance.totalOperations
         << "     |  List: " << setw(10) << listPerformance.totalOperations << "    |\n";
    cout << "+------------------+---------------------------------------------------+\n";
    cout << "| Space Used       | Array: " << setw(7) << arrayPerformance.memoryKB
         << " KB     |  List: " << setw(7) << listPerformance.memoryKB << " KB   |\n";
    cout << "+----------------------------------------------------------------------+\n";

    cout << "\n  ANALYSIS:\n";

    if (arrayPerformance.timeInMs < listPerformance.timeInMs) {
        double percent = ((listPerformance.timeInMs - arrayPerformance.timeInMs) /
                         listPerformance.timeInMs) * 100;
        cout << "    * Array is " << fixed << setprecision(1) << percent
             << "% FASTER\n";
    } else if (listPerformance.timeInMs < arrayPerformance.timeInMs) {
        double percent = ((arrayPerformance.timeInMs - listPerformance.timeInMs) /
                         arrayPerformance.timeInMs) * 100;
        cout << "    * Linked List is " << fixed << setprecision(1) << percent
             << "% FASTER\n";
    } else {
        cout << "    * Both have EQUAL execution time\n";
    }

    if (arrayPerformance.totalOperations > listPerformance.totalOperations) {
        double ratio = (double)arrayPerformance.totalOperations /
                      listPerformance.totalOperations;
        cout << "    * Linked List does " << fixed << setprecision(1) << ratio
             << "x FEWER operations\n";
    } else if (listPerformance.totalOperations > arrayPerformance.totalOperations) {
        double ratio = (double)listPerformance.totalOperations /
                      arrayPerformance.totalOperations;
        cout << "    * Array does " << fixed << setprecision(1) << ratio
             << "x FEWER operations\n";
    } else {
        cout << "    * Both perform EQUAL operations\n";
    }

    if (arrayPerformance.memoryKB < listPerformance.memoryKB) {
        long diff = listPerformance.memoryKB - arrayPerformance.memoryKB;
        cout << "    * Array uses " << diff << " KB LESS memory\n";
    } else if (listPerformance.memoryKB < arrayPerformance.memoryKB) {
        long diff = arrayPerformance.memoryKB - listPerformance.memoryKB;
        cout << "    * Linked List uses " << diff << " KB LESS memory\n";
    }

    cout << "\n  Press ENTER to continue, or type '0' to go back to main menu: ";
}

// 1. Sort operation comparison
void compareSortOperation() {
    int passengerCount = getArrayPassengerCount();

    if (passengerCount == 0) {
        cout << "\n  ERROR: No data loaded. Please load data first.\n";
        return;
    }

    cout << "\n  Testing SORT operation (" << passengerCount << " passengers).\n";

    Timer arrayTimer;
    arrayTimer.start();
    long arrayOps = arraySortByPassengerIDWithCounter();
    arrayPerformance.timeInMs = arrayTimer.stop();
    arrayPerformance.totalOperations = arrayOps;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount);

    Timer listTimer;
    listTimer.start();
    long listOps = listSortByPassengerIDWithCounter();
    listPerformance.timeInMs = listTimer.stop();
    listPerformance.totalOperations = listOps;
    listPerformance.memoryKB = calculateListMemory(passengerCount);

    displayOperationMetrics("Sort Operation");
}

// 2. Search operation comparison
void compareSearchOperation() {
    int passengerCount = getArrayPassengerCount();

    if (passengerCount == 0) {
        cout << "\n  ERROR: No data loaded. Please load data first.\n";
        return;
    }

    int searchID;
    cout << "\n  Enter Passenger ID to search: ";
    cin >> searchID;

    bool arrayFound = false, listFound = false;

    Timer arrayTimer;
    arrayTimer.start();
    long arrayOps = arraySearchWithCounter(searchID, arrayFound);
    arrayPerformance.timeInMs = arrayTimer.stop();
    arrayPerformance.totalOperations = arrayOps;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount);

    Timer listTimer;
    listTimer.start();
    long listOps = listSearchWithCounter(searchID, listFound);
    listPerformance.timeInMs = listTimer.stop();
    listPerformance.totalOperations = listOps;
    listPerformance.memoryKB = calculateListMemory(passengerCount);

    cout << "\n  Result: " << (arrayFound ? "FOUND" : "NOT FOUND") << "\n";

    displayOperationMetrics("Search Operation");
}

// 3. Delete operation comparison
void compareDeleteOperation() {
    int passengerCount = getArrayPassengerCount();

    if (passengerCount == 0) {
        cout << "\n  ERROR: No data loaded. Please load data first.\n";
        return;
    }

    cout << "\n  DELETE Operation Analysis (Theoretical - No actual deletion)\n";
    cout << "  Simulating worst-case: Deleting middle passenger\n";

    long arraySearchOps = passengerCount / 2;
    long arrayShiftOps = passengerCount / 2;
    long arrayTotalOps = arraySearchOps + arrayShiftOps;

    long listSearchOps = passengerCount / 2;
    long listUnlinkOps = 3;
    long listTotalOps = listSearchOps + listUnlinkOps;

    arrayPerformance.timeInMs = arrayTotalOps * 0.001;
    arrayPerformance.totalOperations = arrayTotalOps;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount);

    listPerformance.timeInMs = listTotalOps * 0.001;
    listPerformance.totalOperations = listTotalOps;
    listPerformance.memoryKB = calculateListMemory(passengerCount);

    displayOperationMetrics("Delete/Cancel Operation");
}

// 4. Insert operation comparison
void compareInsertOperation() {
    int passengerCount = getArrayPassengerCount();

    cout << "\n  INSERT Operation Analysis (Theoretical)\n";
    cout << "  Best-case: Inserting at the end\n";

    arrayPerformance.timeInMs = 0.01;
    arrayPerformance.totalOperations = 1;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount + 1);

    listPerformance.timeInMs = 0.01;
    listPerformance.totalOperations = 2;
    listPerformance.memoryKB = calculateListMemory(passengerCount + 1);

    displayOperationMetrics("Insert/Reservation Operation");
}

// 5. Filter operation comparison
void compareFilterOperation() {
    int passengerCount = getArrayPassengerCount();

    if (passengerCount == 0) {
        cout << "\n  ERROR: No data loaded. Please load data first.\n";
        return;
    }

    char searchClass[MAX_CLASS_LENGTH];
    cout << "\n  Enter class to filter (First/Business/Economy): ";
    cin >> searchClass;

    if (searchClass[0] >= 'a' && searchClass[0] <= 'z')
        searchClass[0] -= 32;
    for (int i = 1; searchClass[i] != '\0'; i++) {
        if (searchClass[i] >= 'A' && searchClass[i] <= 'Z')
            searchClass[i] += 32;
    }

    cout << "\n  Testing FILTER operation for class: " << searchClass << "\n";

    Timer arrayTimer;
    arrayTimer.start();
    long arrayOps = arrayFilterWithCounter(searchClass);
    arrayPerformance.timeInMs = arrayTimer.stop();
    arrayPerformance.totalOperations = arrayOps;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount);

    Timer listTimer;
    listTimer.start();
    long listOps = listFilterWithCounter(searchClass);
    listPerformance.timeInMs = listTimer.stop();
    listPerformance.totalOperations = listOps;
    listPerformance.memoryKB = calculateListMemory(passengerCount);

    displayOperationMetrics("Filter Operation");
}

// 6. Display operation comparison
void compareDisplayOperation() {
    int passengerCount = getArrayPassengerCount();

    if (passengerCount == 0) {
        cout << "\n  ERROR: No data loaded. Please load data first.\n";
        return;
    }

    cout << "\n  Testing DISPLAY ALL operation (" << passengerCount << " passengers)\n";

    Timer arrayTimer;
    arrayTimer.start();
    long arrayOps = arrayDisplayWithCounter();
    arrayPerformance.timeInMs = arrayTimer.stop();
    arrayPerformance.totalOperations = arrayOps;
    arrayPerformance.memoryKB = calculateArrayMemory(passengerCount);

    Timer listTimer;
    listTimer.start();
    long listOps = listDisplayWithCounter();
    listPerformance.timeInMs = listTimer.stop();
    listPerformance.totalOperations = listOps;
    listPerformance.memoryKB = calculateListMemory(passengerCount);

    displayOperationMetrics("Display All Passengers Operation");
}

// Main performance menu
void performanceMenu() {
    int choice;
    string input;

    do {
        cout << "\n";
        cout << "========================================================================\n";
        cout << "                  PERFORMANCE COMPARISON MENU                           \n";
        cout << "========================================================================\n";
        cout << "  Select operation to compare:\n\n";
        cout << "    1. Sort Operation (Bubble Sort)\n";
        cout << "    2. Search Operation (Linear Search)\n";
        cout << "    3. Delete Operation (Cancel Reservation)\n";
        cout << "    4. Insert Operation (Make Reservation)\n";
        cout << "    5. Filter Operation (Filter by Class)\n";
        cout << "    6. Display Operation (Display All)\n";
        cout << "    0. Back to Main Menu\n";
        cout << "------------------------------------------------------------------------\n";
        cout << "  Enter your choice (0-6): ";
        cin >> choice;

        switch (choice) {
            case 1:
                compareSortOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 2:
                compareSearchOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 3:
                compareDeleteOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 4:
                compareInsertOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 5:
                compareFilterOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 6:
                compareDisplayOperation();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, input);
                if (input == "0") choice = 0;
                break;

            case 0:
                cout << "\n  Returning to main menu.\n";
                break;

            default:
                cout << "\n  Invalid choice! Please try again.\n";
        }
    } while (choice != 0);
}
