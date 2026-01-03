#pragma once
#include <vector>
#include <string>

struct VitalSigns {
    double heartRate;    // bpm
    double bloodPressure; // mmHg systolic
    double spo2;          // % oxygen saturation
    double timestamp;     // seconds
};

class VitalMonitor {
private:
    std::vector<VitalSigns> data;

public:
    void loadCSV(const std::string& filename); // TO DO: csv files
    std::string analyzeVitals() const;     // Clinical alarm detection
    std::string trendAnalysis() const;     // Linear regression
    void printSummary() const;
    void setData(const std::vector<VitalSigns>& patientData);
};
