#include "../include/PatientVitalMonitor.h"
#include <iostream>

int main() 
{
    VitalMonitor monitor;
    // HARDCODED data for test
    std::cout << " Using HARDCODED test data...\n";

    // Simulate CSV data
    std::vector<VitalSigns> patientData = {
        {72, 120, 98, 0},
        {68, 118, 99, 5},
        {75, 122, 97, 10},
        {82, 130, 96, 15},
        {88, 145, 94, 20},
        {92, 152, 92, 25}
    };
    monitor.setData(patientData);
    monitor.printSummary();

    return 0;
}
