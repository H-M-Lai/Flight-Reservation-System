#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cstring>
#include <limits>
#include "ArraySystem.hpp"
#include "Constants.hpp"
using namespace std;

// Seat occupancy grid for the array-based system.
static bool seatOccupied[MAX_PLANES][MAX_ROWS][MAX_COLS];

int passengerID[MAX_PLANES * SEATS_PER_PLANE];
int passengerFlight[MAX_PLANES * SEATS_PER_PLANE];
int passengerRow[MAX_PLANES * SEATS_PER_PLANE];
int passengerCol[MAX_PLANES * SEATS_PER_PLANE];
char passengerName[MAX_PLANES * SEATS_PER_PLANE][MAX_NAME_LENGTH];
char passengerClass[MAX_PLANES * SEATS_PER_PLANE][MAX_CLASS_LENGTH];

static int totalFlights = 0;

static int passengerCount = 0;

static bool classMatchesRow(const char* cls, int row) {
    if (strcmp(cls, "First") == 0)
        return row >= FIRST_CLASS_START_ROW && row <= FIRST_CLASS_END_ROW;
    if (strcmp(cls, "Business") == 0)
        return row >= BUSINESS_CLASS_START_ROW && row <= BUSINESS_CLASS_END_ROW;
    if (strcmp(cls, "Economy") == 0)
        return row >= ECONOMY_CLASS_START_ROW && row <= ECONOMY_CLASS_END_ROW;
    return false;
}


void loadArrayData(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "[Array] ERROR: Cannot open CSV file.\n";
        return;
    }

    string line;
    getline(file, line); // Skip header

    passengerCount = 0;
    totalFlights = 0;

    // Initialize all flights as unused
    for (int f = 0; f < MAX_PLANES; f++) {
        for (int r = 0; r < MAX_ROWS; r++) {
            for (int c = 0; c < MAX_COLS; c++) {
                seatOccupied[f][r][c] = false;
            }
        }
    }

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, nameStr, rowStr, colStr, classStr;

        getline(ss, idStr, ',');
        getline(ss, nameStr, ',');
        getline(ss, rowStr, ',');
        getline(ss, colStr, ',');
        getline(ss, classStr, ',');

        int id = stoi(idStr);
        int row = stoi(rowStr);
        char colChar = colStr[0];
        int col = colChar - 'A';

        // Skip invalid records from the CSV file.
        if (row < 1 || row > MAX_ROWS) continue;
        if (col < 0 || col >= MAX_COLS) continue;
        if (!classMatchesRow(classStr.c_str(), row)) continue;

        // Skip duplicate passenger IDs.
        bool duplicate = false;
        for (int i = 0; i < passengerCount; i++) {
            if (passengerID[i] == id) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;

        // Find the first flight where this seat is available.
        int assignedFlight = -1;

        for (int f = 0; f < MAX_PLANES; f++) {
            // Initialize this flight the first time it is used.
            if (f >= totalFlights) {
                // Set all seats in this flight to empty.
                for (int r = 0; r < MAX_ROWS; r++)
                    for (int c = 0; c < MAX_COLS; c++)
                        seatOccupied[f][r][c] = false;

                totalFlights++;
            }

            // Check seat availability in this flight.
            if (!seatOccupied[f][row - 1][col]) {
                assignedFlight = f;
                break;
            }
        }

        if (assignedFlight == -1) {
            continue;
        }

        passengerID[passengerCount] = id;
        passengerFlight[passengerCount] = assignedFlight;
        passengerRow[passengerCount] = row;
        passengerCol[passengerCount] = col;
        strcpy(passengerName[passengerCount], nameStr.c_str());
        strcpy(passengerClass[passengerCount], classStr.c_str());

        seatOccupied[assignedFlight][row - 1][col] = true;

        passengerCount++;
    }

    file.close();

    cout << "[Array] Loaded " << passengerCount
         << " passengers across " << totalFlights
         << " flights.\n";
}


void displayArraySeating() {
    if (totalFlights == 0) {
        cout << "No flight data available.\n";
        return;
    }

    int choice;

    while (true) {
        cout << "\nAvailable Flights: 1 to " << totalFlights << endl;
        cout << "Enter Flight Number to view seating (0 to return): ";
        cin >> choice;

        if (choice == 0)
            return;

        if (choice < 1 || choice > totalFlights) {
            cout << "Invalid flight number. Try again.\n";
            continue;
        }

        int flightID = choice - 1;

        cout << "\n--- Flight Number: " << choice << " ---\n";
        cout << "     A B C   D E F\n";

        for (int r = 0; r < MAX_ROWS; r++) {
            cout << setw(2) << (r + 1) << " | ";

            for (int c = 0; c < MAX_COLS; c++) {
                if (seatOccupied[flightID][r][c])
                    cout << "X ";
                else
                    cout << "O ";

                // visual aisle gap
                if (c == 2)
                    cout << "  ";
            }
            cout << endl;
        }

        cout << "\nLegend: X = Occupied, O = Available\n";
    }
}


void displayArrayManifest() {
    if (passengerCount == 0) {
        cout << "No passenger data available.\n";
        return;
    }

    const int PAGE_SIZE = 20;
    int shown = 0;

    // Clear leftover newline before pagination input.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n========== ARRAY-BASED PASSENGER MANIFEST ==========\n";
    cout << "Total Passengers: " << passengerCount << "\n\n";

    cout << left
         << setw(10) << "ID"
         << setw(22) << "Name"
         << setw(8)  << "Flight"
         << setw(8)  << "Seat"
         << setw(12) << "Class"
         << "\n";

    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < passengerCount; i++) {
        char seatColChar = char('A' + passengerCol[i]);

        cout << left
             << setw(10) << passengerID[i]
             << setw(22) << passengerName[i]
             << setw(8)  << (passengerFlight[i] + 1)
             << setw(8)  << (to_string(passengerRow[i]) + seatColChar)
             << setw(12) << passengerClass[i]
             << "\n";

        shown++;

        if (shown % PAGE_SIZE == 0 && i != passengerCount - 1) {
            cout << "\nPress ENTER to continue, or type 0 and ENTER to return: ";

            string input;
            getline(cin, input);  

            if (input == "0")
                return;
        }
    }

    cout << "\n--- End of Passenger Manifest ---\n";
}


void arrayMakeReservation() {
    int id, row;
    char colChar;
    char name[MAX_NAME_LENGTH];
    char classType[MAX_CLASS_LENGTH];

    if (passengerCount == 0) {
        id = 1;
    } else {
        id = passengerID[0];
        for (int i = 1; i < passengerCount; i++) {
            if (passengerID[i] > id)
                id = passengerID[i];
        }
        id++; // next available ID
    }

    cout << "\n=== MAKE NEW RESERVATION ===\n";
    cout << "Auto-generated Passenger ID: " << id << "\n\n";

    cin.ignore(); // clear leftover newline
    cout << "Enter Passenger Name: ";
    cin.getline(name, MAX_NAME_LENGTH);

    cout << "Enter Class (First / Business / Economy): ";
    cin.getline(classType, MAX_CLASS_LENGTH);

    if (classType[0] >= 'a' && classType[0] <= 'z')
        classType[0] -= 32; 

    for (int i = 1; classType[i] != '\0'; i++) {
        if (classType[i] >= 'A' && classType[i] <= 'Z')
            classType[i] += 32; 
    }

    if (strcmp(classType, "First") != 0 &&
        strcmp(classType, "Business") != 0 &&
        strcmp(classType, "Economy") != 0) {
        cout << "Invalid class.\n";
        return;
    }

    if (strcmp(classType, "First") == 0) {
        cout << "Enter Seat Row (" 
             << FIRST_CLASS_START_ROW << " - " 
             << FIRST_CLASS_END_ROW << "): ";
    }
    else if (strcmp(classType, "Business") == 0) {
        cout << "Enter Seat Row (" 
             << BUSINESS_CLASS_START_ROW << " - " 
             << BUSINESS_CLASS_END_ROW << "): ";
    }
    else {
        cout << "Enter Seat Row (" 
             << ECONOMY_CLASS_START_ROW << " - " 
             << ECONOMY_CLASS_END_ROW << "): ";
    }

    while (true) {
        cin >> row;

        if (row < 1 || row > MAX_ROWS) {
            cout << "Invalid row. Try again: ";
            continue;
        }

        if (!classMatchesRow(classType, row)) {
            cout << "Seat row does not match class. Try again: ";
            continue;
        }

        break;
    }

    cout << "Enter Seat Column (A - F): ";
    cin >> colChar;

    if (colChar >= 'a' && colChar <= 'z')
    colChar -= 32;

    int col = colChar - 'A';

    if (col < 0 || col >= MAX_COLS) {
        cout << "Invalid seat column.\n";
        return;
    }

    int assignedFlight = -1;

    for (int f = 0; f < MAX_PLANES; f++) {

        // Initialize flight seats if this flight is newly created.
        if (f >= totalFlights) {
            for (int r = 0; r < MAX_ROWS; r++)
                for (int c = 0; c < MAX_COLS; c++)
                    seatOccupied[f][r][c] = false;

            totalFlights++;
        }

        if (!seatOccupied[f][row - 1][col]) {
            assignedFlight = f;
            break;
        }
    }

    if (assignedFlight == -1) {
        cout << "No available flight for this seat.\n";
        return;
    }

    passengerID[passengerCount] = id;
    passengerFlight[passengerCount] = assignedFlight;
    passengerRow[passengerCount] = row;
    passengerCol[passengerCount] = col;
    strcpy(passengerName[passengerCount], name);
    strcpy(passengerClass[passengerCount], classType);

    seatOccupied[assignedFlight][row - 1][col] = true;
    passengerCount++;

    cout << "\nReservation successful!\n";
    cout << "Flight Number : " << (assignedFlight + 1) << endl;
    cout << "Seat          : " << row << colChar << endl;
}


void arraySeatLookup() {
    if (passengerCount == 0) {
        cout << "No passenger data available.\n";
        return;
    }

    int searchID;

    while (true) {
        cout << "\nEnter Passenger ID to search (0 to return): ";
        cin >> searchID;

        if (searchID == 0)
            return;

        bool found = false;

        for (int i = 0; i < passengerCount; i++) {
            if (passengerID[i] == searchID) {
                char seatColChar = char('A' + passengerCol[i]);

                cout << "\nPassenger Found!\n";
                cout << "-------------------------\n";
                cout << "Passenger ID   : " << passengerID[i] << endl;
                cout << "Name           : " << passengerName[i] << endl;
                cout << "Class          : " << passengerClass[i] << endl;
                cout << "Flight Number  : " << (passengerFlight[i] + 1) << endl;
                cout << "Seat           : " << passengerRow[i] << seatColChar << endl;

                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Passenger ID not found. Try again.\n";
        }
    }
}


void arrayCancelReservation() {
    if (passengerCount == 0) {
        cout << "No passenger data available.\n";
        return;
    }

    int cancelID;

    while (true) {
        cout << "\nEnter Passenger ID to cancel (0 to return): ";
        cin >> cancelID;

        if (cancelID == 0)
            return;

        bool found = false;

        for (int i = 0; i < passengerCount; i++) {
            if (passengerID[i] == cancelID) {
                int flightID = passengerFlight[i];
                int row = passengerRow[i] - 1;
                int col = passengerCol[i];

                seatOccupied[flightID][row][col] = false;

                for (int j = i; j < passengerCount - 1; j++) {
                    passengerID[j] = passengerID[j + 1];
                    passengerFlight[j] = passengerFlight[j + 1];
                    passengerRow[j] = passengerRow[j + 1];
                    passengerCol[j] = passengerCol[j + 1];
                    strcpy(passengerName[j], passengerName[j + 1]);
                    strcpy(passengerClass[j], passengerClass[j + 1]);
                }

                passengerCount--;

                cout << "\nReservation cancelled successfully.\n";
                cout << "Passenger ID " << cancelID << " removed.\n";

                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Passenger ID not found. Try again.\n";
        }
    }
}

void arraySortByPassengerID(){
    
    if (passengerCount == 0){
        cout << "No passenger data available to sort.\n";
        return;
    }
    // Bubble sort by passenger ID.
    for (int i = 0; i< passengerCount -1; i++){
        for (int j = 0; j < passengerCount - i -1; j++){
            if (passengerID[j] > passengerID[j + 1]){
                int tempID = passengerID[j];
                passengerID[j] = passengerID[j + 1];
                passengerID[j + 1] = tempID;

                int tempFlight = passengerFlight[j];
                passengerFlight[j] = passengerFlight[j + 1];
                passengerFlight[j + 1] = tempFlight;

                int tempRow = passengerRow[j];
                passengerRow[j] = passengerRow[j + 1];
                passengerRow[j + 1] = tempRow;

                int tempCol = passengerCol[j];
                passengerCol[j] = passengerCol[j + 1];
                passengerCol[j + 1] = tempCol;

                char tempName[MAX_NAME_LENGTH];
                strcpy(tempName, passengerName[j]);
                strcpy(passengerName[j], passengerName[j + 1]);
                strcpy(passengerName[j + 1], tempName);

                char tempClass[MAX_CLASS_LENGTH];
                strcpy(tempClass, passengerClass[j]);
                strcpy(passengerClass[j], passengerClass[j + 1]);
                strcpy(passengerClass[j + 1], tempClass);
            }
        }
    }
    cout << "\n[Success] Passengers sorted by ID (Ascending). \n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n" << left
         << setw(10) << "Index"
         << setw(15) << "PassengerID"
         << setw(20) << "Name" 
         << setw(10) << "Flight" 
         << setw(10) << "Seat" 
         << setw(15) << "Class" << endl;

    cout << string(75, '-') << endl;

    for(int i = 0; i < passengerCount; i++) {
        char seatColChar = (char)('A' + passengerCol[i]);
        string seatStr = to_string(passengerRow[i])  + seatColChar;

        cout << left 
             << setw(10) << i 
             << setw(15) << passengerID[i] 
             << setw(20) << passengerName[i] 
             << setw(10) << (passengerFlight[i] + 1) 
             << setw(10) << seatStr 
             << setw(15) << passengerClass[i] << endl;

        if((i + 1) % 20 == 0 && (i + 1) < passengerCount){
            cout << "\n---> Press ENTER to see next 20 rows, or type 0 to stop:";
            string input;
            getline(cin, input);
            if (input == "0") break;
        }
    }
}

void arrayFilterByClass(){
    if (passengerCount == 0){
        cout << "No pssenger data available.\n";
        return;
    }

    char searchClass[MAX_CLASS_LENGTH];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Class to filter (First/ Business/ Economy): ";
    cin.getline(searchClass, MAX_CLASS_LENGTH);

    if (searchClass[0] >= 'a' && searchClass[0] <= 'z') searchClass[0] -=32;
    for (int i = 1; searchClass[i] != '\0'; i++) {
        if (searchClass[i] >= 'A' && searchClass[i] <= 'Z') searchClass[i] += 32;
    }

    cout << "\nShowing result for Class: " << searchClass << endl;
    cout << left
         << setw(10) << "Index"
         << setw(15) << "PassengerID"
         << setw(20) << "Name"
         << setw(10) << "Flight"
         << setw(10) << "Seat"
         << setw(15) << "Class" << endl;
    cout << string(75, '-') << endl;

    int matchCount = 0;
    bool foundAny = false;

    for (int i = 0; i < passengerCount; i++){
        if(strcmp(passengerClass[i], searchClass) == 0){
            foundAny = true;
            matchCount++;

            char seatColChar = (char)('A' + passengerCol[i]);
            string seatStr = to_string(passengerRow[i]) + seatColChar;

            cout << left
                 << setw(10) << i 
                 << setw(15) << passengerID[i] 
                 << setw(20) << passengerName[i] 
                 << setw(10) << (passengerFlight[i] + 1) 
                 << setw(10) << seatStr 
                 << setw(15) << passengerClass[i] << endl;
            if (matchCount % 20 == 0) {
                cout << "\n---> Press ENTER to see next 20 rows, or type 0 to stop:";
                string input;
                getline(cin, input);
                if(input == "0") return; 
            }
        }
    }

    if(!foundAny){
        cout << "No Passenger found in class: " << searchClass << endl;
    }else{
        cout << "\n--- End of Filtered List (" << matchCount << " passenger found) ---\n";
    }
}


int getArrayPassengerCount() {
    return passengerCount;
}

// Helper for performance benchmarking.
long arraySortByPassengerIDWithCounter() {
    if (passengerCount == 0) {
        return 0;
    }
    
    long operationCount = 0; 
    
    // Uses the same bubble sort logic as arraySortByPassengerID().
    for (int i = 0; i < passengerCount - 1; i++) {
        for (int j = 0; j < passengerCount - i - 1; j++) {
            operationCount++; 
            
            if (passengerID[j] > passengerID[j + 1]) {
                int tempID = passengerID[j];
                passengerID[j] = passengerID[j + 1];
                passengerID[j + 1] = tempID;

                int tempFlight = passengerFlight[j];
                passengerFlight[j] = passengerFlight[j + 1];
                passengerFlight[j + 1] = tempFlight;

                int tempRow = passengerRow[j];
                passengerRow[j] = passengerRow[j + 1];
                passengerRow[j + 1] = tempRow;

                int tempCol = passengerCol[j];
                passengerCol[j] = passengerCol[j + 1];
                passengerCol[j + 1] = tempCol;

                char tempName[MAX_NAME_LENGTH];
                strcpy(tempName, passengerName[j]);
                strcpy(passengerName[j], passengerName[j + 1]);
                strcpy(passengerName[j + 1], tempName);

                char tempClass[MAX_CLASS_LENGTH];
                strcpy(tempClass, passengerClass[j]);
                strcpy(passengerClass[j], passengerClass[j + 1]);
                strcpy(passengerClass[j + 1], tempClass);
            }
        }
    }
    
    return operationCount;
}

long arraySearchWithCounter(int searchID, bool& found) {
    long operationCount = 0;
    found = false;

    for (int i = 0; i < passengerCount; i++) {
        operationCount++; // Increment for every ID checked
        if (passengerID[i] == searchID) {
            found = true;
            break;
        }
    }

    return operationCount;
}

long arrayFilterWithCounter(const char* searchClass) {
    long operationCount = 0;
    
    for (int i = 0; i < passengerCount; i++) {
        operationCount++; 
        
        if (strcmp(passengerClass[i], searchClass) == 0) {
        }
    }
    
    return operationCount;
}

long arrayDisplayWithCounter() {
    long operationCount = 0;

    for (int i = 0; i < passengerCount; i++) {
        operationCount++;
    }
    
    return operationCount;
}


