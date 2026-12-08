#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
 
using namespace std;

// 1. Structure to store appliance details 
struct Appliance {
    string name;
    double wattage;        // Power in Watts
    double peakHours;      // Hours used during Peak Hours (6 PM - 10 PM)
    double offPeakHours;   // Hours used during Off-Peak Hours
};

// Function Prototypes 
void inputAppliances(Appliance* list, int count);
void analyzeLoad(Appliance* list, int count, double normalRate, double peakRate);
void saveReportToFile(Appliance* list, int count, double totalUnits, double totalCost, string peakAppliance);