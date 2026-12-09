#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// 1. Structure to store appliance details (Peak & Off-Peak separated) Added by irfan
struct Appliance {
    string name;
    double wattage;        // Power in Watts
    double peakHours;      // Hours used during Peak Hours (6 PM - 10 PM)
    double offPeakHours;   // Hours used during Off-Peak Hours
};

// Function Prototypes (Using Pointers and Arrays) Added by irfan
void inputAppliances(Appliance* list, int count);
void analyzeLoad(Appliance* list, int count, double normalRate, double peakRate);
void saveReportToFile(Appliance* list, int count, double totalUnits, double totalCost, string peakAppliance);

int main() // Added by Fawad
{
    int numAppliances;
    // Pakistan (IESCO/WAPDA) approximate tariff rates in PKR
    const double NORMAL_RATE = 45.0; // Rs. per unit (kWh) for Off-Peak
    const double PEAK_RATE = 60.0;   // Rs. per unit (kWh) during Peak Hours

    cout << "====================================================\n";
    cout << "   SMART HOUSEHOLD ENERGY LOAD & PEAK CALCULATOR    \n";
    cout << "====================================================\n";
    cout << "Tariff Rates -> Off-Peak: Rs. " << NORMAL_RATE << "/kWh | Peak: Rs. " << PEAK_RATE << "/kWh\n\n";

    cout << "Enter total number of appliances to analyze: ";
    cin >> numAppliances;

    // Input validation using conditional & loop
    while (numAppliances <= 0 || numAppliances > 50) {
        cout << "Invalid count! Please enter a number between 1 and 50: ";
        cin >> numAppliances;
    }

    // 2. Array of Structures
    Appliance appliances[50];

    // 3. Pointer pointing to the array
    Appliance* ptr = appliances;

    // Calling user-defined functions
    inputAppliances(ptr, numAppliances);
    analyzeLoad(ptr, numAppliances, NORMAL_RATE, PEAK_RATE);

    return 0;
}

// Function to take user input using Pointer arithmetic. Added by Fawad
void inputAppliances(Appliance* list, int count) {
    for (int i = 0; i < count; i++) {
        cout << "\n--- Appliance #" << (i + 1) << " ---\n";
        cout << "Enter Appliance Name (e.g., AC, Fridge, Fan): ";
        cin.ignore();
        getline(cin, (list + i)->name);

        cout << "Enter Power Rating (in Watts): ";
        cin >> (list + i)->wattage;

        cout << "Enter Peak Hours Usage (6 PM - 10 PM, max 4 hrs): ";
        cin >> (list + i)->peakHours;

        cout << "Enter Off-Peak Hours Usage (Remaining day): ";
        cin >> (list + i)->offPeakHours;
    }
}
