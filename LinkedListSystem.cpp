#include <fstream>
#include <sstream>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits>
#include "Constants.hpp"
#include "LinkedListSystem.hpp"
using namespace std;


// Global state for the linked list version.

// Head and tail pointers allow O(1) insertion at the end.
PassengerNode* head = nullptr;
PassengerNode* tail = nullptr;

static int passengerCount = 0;
static int totalFlights = 0;


static bool classMatchesRow(const char* cls, int row) {
    if (strcmp(cls, "First") == 0)
        return row >= FIRST_CLASS_START_ROW && row <= FIRST_CLASS_END_ROW;
    if (strcmp(cls, "Business") == 0)
        return row >= BUSINESS_CLASS_START_ROW && row <= BUSINESS_CLASS_END_ROW;
    if (strcmp(cls, "Economy") == 0)
        return row >= ECONOMY_CLASS_START_ROW && row <= ECONOMY_CLASS_END_ROW;
    return false;
}

static void appendNode(PassengerNode* newNode) {
    if (head == nullptr) {
        // First node becomes both head and tail.
        head = newNode;
        tail = newNode;
    } else {
        // Append node at the tail.
        tail->next = newNode;
        tail = newNode;
    }
    passengerCount++;
}

static int findMaxPassengerID() {
    int maxID = 0;
    PassengerNode* current = head;
    while (current != nullptr) {
        if (current->passengerID > maxID)
            maxID = current->passengerID;
        current = current->next;
    }
    return maxID;
}

static bool passengerIDExists(int id) {
    PassengerNode* current = head;
    while (current != nullptr) {
        if (current->passengerID == id)
            return true;
        current = current->next;
    }
    return false;
}

static PassengerNode* findPassengerByID(int id) {
    PassengerNode* current = head;
    while (current != nullptr) {
        if (current->passengerID == id)
            return current;
        current = current->next;
    }
    return nullptr;
}

// Check seat occupancy by traversing the linked list.
static bool isSeatTaken(int flight, int row, int col) {
    PassengerNode* current = head;
    while (current != nullptr) {
        if (current->flightID == flight && current->seatRow == row && current->seatCol == col) {
            return true; // Seat is already occupied.
        }
        current = current->next;
    }
    return false; // Seat is available.
}



void loadLinkedListData(const char* filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "[Linked List] ERROR: Cannot open CSV file.\n";
        return;
    }

    string line;
    getline(file, line); // Skip CSV header row

    // Free existing linked list
    while (head != nullptr) {
        PassengerNode* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    passengerCount = 0;
    totalFlights = 0;



    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, nameStr, rowStr, colStr, classStr;

        getline(ss, idStr, ',');
        getline(ss, nameStr, ',');
        getline(ss, rowStr, ',');
        getline(ss, colStr, ',');
        getline(ss, classStr, ',');

        // Parse one CSV record.
        int id = stoi(idStr);
        int row = stoi(rowStr);
        char colChar = colStr[0];
        int col = colChar - 'A';

        if (row < 1 || row > MAX_ROWS) continue;
        if (col < 0 || col >= MAX_COLS) continue;
        if (!classMatchesRow(classStr.c_str(), row)) continue;

        // Check for duplicate passenger ID.
        if (passengerIDExists(id)) continue;

        // Find the first flight where this seat is available.
        int assignedFlight = -1;

        for (int f = 0; f < MAX_PLANES; f++) {
            if (f >= totalFlights) totalFlights++; 

            if (!isSeatTaken(f, row, col)) { 
                assignedFlight = f;
                break;
            }
        }

        // Skip record if no flight has this seat available.
        if (assignedFlight == -1)
            continue;

        PassengerNode* newNode = new PassengerNode;
        newNode->passengerID = id;
        newNode->flightID = assignedFlight;
        newNode->seatRow = row;
        newNode->seatCol = col;
        strcpy(newNode->name, nameStr.c_str());
        strcpy(newNode->classType, classStr.c_str());
        newNode->next = nullptr;

        appendNode(newNode);
    }

    file.close();

    cout << "[Linked List] Loaded " << passengerCount
         << " passengers across " << totalFlights
         << " flights.\n";
}




void displayLinkedListSeating() {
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

        int flightID = choice - 1; // Convert to 0-based index

        cout << "\n--- Flight Number: " << choice << " ---\n";
        cout << "     A B C   D E F\n";

        // Display the seating grid by checking each seat in the list.
        for (int r = 0; r < MAX_ROWS; r++) {
            cout << setw(2) << (r + 1) << " | ";
            for (int c = 0; c < MAX_COLS; c++) {
                // Check each seat through list traversal (O(n * 180)).
                if (isSeatTaken(flightID, r + 1, c)) 
                    cout << "X ";
                else
                    cout << "O ";

                // Visual aisle gap between columns C and D
                if (c == 2) 
                    cout << "  ";
            }
            cout << endl;
        }

        cout << "\nLegend: X = Occupied, O = Available\n";
    }
}


void displayLinkedListManifest() {
    if (passengerCount == 0) {
        cout << "No passenger data available.\n";
        return;
    }

    const int PAGE_SIZE = 20;
    int shown = 0;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n========== LINKED LIST PASSENGER MANIFEST ==========\n";
    cout << "Total Passengers: " << passengerCount << "\n\n";

    cout << left
         << setw(10) << "ID"
         << setw(22) << "Name"
         << setw(8)  << "Flight"
         << setw(8)  << "Seat"
         << setw(12) << "Class"
         << "\n";

    cout << "-------------------------------------------------------------\n";

    PassengerNode* current = head;

    while (current != nullptr) {
        char seatColChar = char('A' + current->seatCol);

        cout << left
             << setw(10) << current->passengerID
             << setw(22) << current->name
             << setw(8)  << (current->flightID + 1)
             << setw(8)  << (to_string(current->seatRow) + seatColChar)
             << setw(12) << current->classType
             << "\n";

        shown++;

        if (shown % PAGE_SIZE == 0 && current->next != nullptr) {
            cout << "\nPress ENTER to continue, or type 0 and ENTER to return: ";

            string input;
            getline(cin, input);

            if (input == "0")
                return;
        }

        current = current->next;
    }

    cout << "\n--- End of Passenger Manifest ---\n";
}

// Reservation insertion

void listMakeReservation() {
    int row;
    char colChar;
    char name[MAX_NAME_LENGTH];
    char classType[MAX_CLASS_LENGTH];

    int id = findMaxPassengerID() + 1;

    cout << "\n=== MAKE NEW RESERVATION ===\n";
    cout << "Auto-generated Passenger ID: " << id << "\n\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter passenger name: ";
    cin.getline(name, MAX_NAME_LENGTH);

    cout << "\nSelect Class:\n";
    cout << "  1. First (Rows 1-3)\n";
    cout << "  2. Business (Rows 4-10)\n";
    cout << "  3. Economy (Rows 11-30)\n";
    cout << "Enter choice (1-3): ";

    int classChoice;
    cin >> classChoice;

    switch (classChoice) {
        case 1:
            strcpy(classType, "First");
            break;
        case 2:
            strcpy(classType, "Business");
            break;
        case 3:
            strcpy(classType, "Economy");
            break;
        default:
            cout << "Invalid class selection.\n";
            return;
    }

    cout << "\nEnter seat row";
    if (strcmp(classType, "First") == 0)
        cout << " (1-3): ";
    else if (strcmp(classType, "Business") == 0)
        cout << " (4-10): ";
    else
        cout << " (11-30): ";

    cin >> row;

    // Validate row
    if (row < 1 || row > MAX_ROWS) {
        cout << "Invalid row number.\n";
        return;
    }

    // Validate class and row compatibility.
    if (!classMatchesRow(classType, row)) {
        cout << "Row " << row << " is not valid for " << classType << " class.\n";
        return;
    }

    cout << "Enter seat column (A-F): ";
    cin >> colChar;

    // Normalize to uppercase.
    if (colChar >= 'a' && colChar <= 'z')
        colChar -= 32;

    int col = colChar - 'A';

    // Validate column
    if (col < 0 || col >= MAX_COLS) {
        cout << "Invalid column. Must be A-F.\n";
        return;
    }

    int assignedFlight = -1;

    for (int f = 0; f < MAX_PLANES; f++) {
        // Track newly used flights.
        if (f >= totalFlights) {
            totalFlights++;
        }

        // Check seat usage with list traversal.
        if (!isSeatTaken(f, row, col)) {
            assignedFlight = f;
            break;
        }
    }

    if (assignedFlight == -1) {
        cout << "No available flight for this seat. System full.\n";
        return;
    }

    PassengerNode* newNode = new PassengerNode;
    newNode->passengerID = id;
    newNode->flightID = assignedFlight;
    newNode->seatRow = row;
    newNode->seatCol = col;
    strcpy(newNode->name, name);
    strcpy(newNode->classType, classType);
    newNode->next = nullptr;

    // Append at tail in O(1) using tail pointer.
    appendNode(newNode);



    cout << "\nReservation successful!\n";
    cout << "Passenger ID  : " << id << endl;
    cout << "Flight Number : " << (assignedFlight + 1) << endl;
    cout << "Seat          : " << row << colChar << endl;
}


void listSeatLookup() {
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

        PassengerNode* found = findPassengerByID(searchID);

        if (found != nullptr) {
            char seatColChar = char('A' + found->seatCol);

            cout << "\nPassenger Found!\n";
            cout << "-------------------------\n";
            cout << "Passenger ID   : " << found->passengerID << endl;
            cout << "Name           : " << found->name << endl;
            cout << "Class          : " << found->classType << endl;
            cout << "Flight Number  : " << (found->flightID + 1) << endl;
            cout << "Seat           : " << found->seatRow << seatColChar << endl;
        } else {
            cout << "Passenger ID not found. Try again.\n";
        }
    }
}



void listCancelReservation() {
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

        PassengerNode* current = head;
        PassengerNode* previous = nullptr;
        bool found = false;

        while (current != nullptr) {
            if (current->passengerID == cancelID) {
                found = true;
                break;
            }
            previous = current;
            current = current->next;
        }

        if (!found) {
            cout << "Passenger ID not found. Try again.\n";
            continue;
        }


        if (previous == nullptr) {
            head = current->next;
            
            if (head == nullptr)
                tail = nullptr;
        } else {
            previous->next = current->next;
            
            if (current->next == nullptr)
                tail = previous;
        }

        delete current;
        passengerCount--;

        cout << "\nReservation cancelled successfully.\n";
        cout << "Passenger ID " << cancelID << " removed.\n";
    }
}


void listSortByPassengerID() {

    // Bubble sort by passenger ID using pointer swaps.
    if (head == nullptr || head->next == nullptr) {
            cout << "No passenger data available to sort or list too small.\n";
            return;
        }

        bool swapped;
        do {
            swapped = false;
            PassengerNode** currentPtr = &head; // Points to the previous node's next link.

            while ((*currentPtr)->next != nullptr) {
                PassengerNode* a = *currentPtr;
                PassengerNode* b = a->next;

                if (a->passengerID > b->passengerID) {
                    a->next = b->next;
                    b->next = a;
                    *currentPtr = b;

                    // Update tail pointer when needed.
                    if (a->next == nullptr) {
                        tail = a;
                    }

                    swapped = true;
                }
                // Move to the next pair.
                currentPtr = &((*currentPtr)->next);
            }
        } while (swapped);

        cout << "\n[Success] Passengers sorted by ID (Ascending) using Pointer Swapping.\n";

    // Display sorted results with pagination.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n" << left
         << setw(10) << "Index"
         << setw(15) << "PassengerID"
         << setw(20) << "Name"
         << setw(10) << "Flight"
         << setw(10) << "Seat"
         << setw(15) << "Class" << endl;

    cout << string(75, '-') << endl;

    PassengerNode* current = head;
    int index = 0;

    while (current != nullptr) {
        char seatColChar = (char)('A' + current->seatCol);
        string seatStr = to_string(current->seatRow) + seatColChar;

        cout << left
             << setw(10) << index
             << setw(15) << current->passengerID
             << setw(20) << current->name
             << setw(10) << (current->flightID + 1)
             << setw(10) << seatStr
             << setw(15) << current->classType << endl;

        index++;

        if (index % 20 == 0 && current->next != nullptr) {
            cout << "\n---> Press ENTER to see next 20 rows, or type 0 to stop: ";
            string input;
            getline(cin, input);
            if (input == "0")
                break;
        }

        current = current->next;
    }
}



void listFilterByClass() {
    if (passengerCount == 0) {
        cout << "No passenger data available.\n";
        return;
    }

    char searchClass[MAX_CLASS_LENGTH];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Class to filter (First/Business/Economy): ";
    cin.getline(searchClass, MAX_CLASS_LENGTH);

    if (searchClass[0] >= 'a' && searchClass[0] <= 'z')
        searchClass[0] -= 32;
    
   
    for (int i = 1; searchClass[i] != '\0'; i++) {
        if (searchClass[i] >= 'A' && searchClass[i] <= 'Z')
            searchClass[i] += 32;
    }

    cout << "\nShowing results for Class: " << searchClass << endl;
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
    PassengerNode* current = head;
    int globalIndex = 0;

    while (current != nullptr) {
        if (strcmp(current->classType, searchClass) == 0) {
            foundAny = true;
            matchCount++;

            char seatColChar = (char)('A' + current->seatCol);
            string seatStr = to_string(current->seatRow) + seatColChar;

            cout << left
                 << setw(10) << globalIndex
                 << setw(15) << current->passengerID
                 << setw(20) << current->name
                 << setw(10) << (current->flightID + 1)
                 << setw(10) << seatStr
                 << setw(15) << current->classType << endl;

            if (matchCount % 20 == 0) {
                cout << "\n---> Press ENTER to see next 20 rows, or type 0 to stop: ";
                string input;
                getline(cin, input);
                if (input == "0")
                    return;
            }
        }

        globalIndex++;
        current = current->next;
    }

    if (!foundAny) {
        cout << "No passengers found in class: " << searchClass << endl;
    } else {
        cout << "\n--- End of Filtered List (" << matchCount 
             << " passenger(s) found) ---\n";
    }
}


int getListPassengerCount() {
    return passengerCount;
}

long listSortByPassengerIDWithCounter() {
    if (passengerCount == 0) {
        return 0;
    }

    long operationCount = 0;
    
    for (int i = 0; i < passengerCount - 1; i++) {
        PassengerNode* current = head;
        
        for (int j = 0; j < passengerCount - i - 1; j++) {
            operationCount++;
            
            if (current->passengerID > current->next->passengerID) {
                
                int tempID = current->passengerID;
                current->passengerID = current->next->passengerID;
                current->next->passengerID = tempID;

                int tempFlight = current->flightID;
                current->flightID = current->next->flightID;
                current->next->flightID = tempFlight;

                int tempRow = current->seatRow;
                current->seatRow = current->next->seatRow;
                current->next->seatRow = tempRow;

                int tempCol = current->seatCol;
                current->seatCol = current->next->seatCol;
                current->next->seatCol = tempCol;

                char tempName[MAX_NAME_LENGTH];
                strcpy(tempName, current->name);
                strcpy(current->name, current->next->name);
                strcpy(current->next->name, tempName);

                char tempClass[MAX_CLASS_LENGTH];
                strcpy(tempClass, current->classType);
                strcpy(current->classType, current->next->classType);
                strcpy(current->next->classType, tempClass);
            }
            
            current = current->next;
        }
    }

    return operationCount;
}

long listSearchWithCounter(int searchID, bool& found) {
    long operationCount = 0;
    found = false;
    
    PassengerNode* current = head;
    
    while (current != nullptr) {
        operationCount++;
        if (current->passengerID == searchID) {
            found = true;
            break;
        }
        current = current->next;
    }
    
    return operationCount;
}

long listFilterWithCounter(const char* searchClass) {
    long operationCount = 0;
    
    PassengerNode* current = head;
    
    while (current != nullptr) {
        operationCount++; 
        
        if (strcmp(current->classType, searchClass) == 0) {
        }
        
        current = current->next;
    }
    
    return operationCount;
}

long listDisplayWithCounter() {
    long operationCount = 0;
    
    PassengerNode* current = head;

    while (current != nullptr) {
        operationCount++;
        current = current->next;
    }
    
    return operationCount;
}

