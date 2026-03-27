#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

// Aircraft seating setup
#define MAX_ROWS 30            // Rows per plane
#define MAX_COLS 6             // Seats per row (A-F)
#define SEATS_PER_PLANE 180    // MAX_ROWS * MAX_COLS

// Capacity planning
// 10,000 passengers / 180 seats is about 56 planes, so 100 is a safe buffer.
#define MAX_PLANES 100

// Passenger data limits
#define MAX_NAME_LENGTH 50
#define MAX_CLASS_LENGTH 20

// Class-to-row mapping
#define FIRST_CLASS_START_ROW 1
#define FIRST_CLASS_END_ROW   3

#define BUSINESS_CLASS_START_ROW 4
#define BUSINESS_CLASS_END_ROW   10

#define ECONOMY_CLASS_START_ROW 11
#define ECONOMY_CLASS_END_ROW   30

#endif
