#include "../include/PatientVitalMonitor.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

// TO DO: no csv file yet
void VitalMonitor::loadCSV(const std::string& filename) 
{
    std::ifstream file(filename);
    std::string line;

    // Skip header
    std::getline(file, line);

    while (std::getline(file, line)) 
    {
        std::istringstream iss(line);
        VitalSigns vs;
        char comma;
        iss >> vs.timestamp >> comma >> vs.heartRate >> comma
            >> vs.bloodPressure >> comma >> vs.spo2;
        data.push_back(vs);
    }
}

std::string VitalMonitor::analyzeVitals() const
{
    std::string report;
    int alarms = 0;

    for (const auto& vs : data) 
    {
        // Clinical thresholds (hospital standards)
        if (vs.heartRate < 60 || vs.heartRate > 100) alarms++;
        if (vs.bloodPressure > 140) alarms++;
        if (vs.spo2 < 95) alarms++;
    }

    report += "Alarms triggered: " + std::to_string(alarms) + "\n";
    if (alarms > data.size() * 0.1) 
        report += "CRITICAL PATIENT - ICU!\n";
    else if (alarms > 0) 
        report += " Elevated vitals - Monitor closely\n";
    return report;
}

std::string VitalMonitor::trendAnalysis() const
{
    if (data.size() < 2) return "Insufficient data";

    // Simple linear regression (heart rate trend)
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x2 = 0;
    for (const auto& vs : data) 
    {
        sum_x += vs.timestamp;
        sum_y += vs.heartRate;
        sum_xy += vs.timestamp * vs.heartRate;
        sum_x2 += vs.timestamp * vs.timestamp;
    }

    double n = data.size();
    double slope = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);

    std::string trend = slope > 0 ? " Rising HR" : " Stable HR";
    return "Heart Rate trend: " + trend + " (slope=" + std::to_string(slope) + ")";
}

void VitalMonitor::printSummary() const 
{
    std::cout << "\n=== PATIENT VITAL MONITOR (Medical Informatics) ===\n";
    std::cout << "Samples: " << data.size() << "\n";
    std::cout << analyzeVitals();
    std::cout << trendAnalysis() << "\n";

    if (!data.empty()) 
    {
        std::cout << "Latest: HR=" << data.back().heartRate
            << " bpm, BP=" << data.back().bloodPressure
            << " mmHg, SpO2=" << data.back().spo2 << "%\n";
    }
}

// For hardcoded test data
void VitalMonitor::setData(const std::vector<VitalSigns>& patientData) 
{
    data = patientData;
    std::cout << " Loaded " << data.size() << " patient samples\n";
}

