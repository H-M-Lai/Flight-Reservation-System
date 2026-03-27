#ifndef PERFORMANCE_H
#define PERFORMANCE_H

#include <string>
#include <chrono>

using namespace std;

// Structure to hold performance metrics
struct PerformanceMetrics {
    string operationName;
    double timeInMs;
    long memoryKB;
    long totalOperations;
};

// Global performance tracking variables
extern PerformanceMetrics arrayPerformance;
extern PerformanceMetrics listPerformance;

// Timer class
class Timer {
private:
    chrono::high_resolution_clock::time_point startTime;
    
public:
    void start();
    double stop();
};

// Function declarations
long calculateArrayMemory(int numberOfPassengers);
long calculateListMemory(int numberOfPassengers);
void performanceMenu();

#endif