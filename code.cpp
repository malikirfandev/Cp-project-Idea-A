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
// Function to calculate units, cost, spikes, and give suggestions
void analyzeLoad(Appliance* list, int count, double normalRate, double peakRate) {
    double totalDailyPeakUnits = 0.0;
    double totalDailyOffPeakUnits = 0.0;
    double totalDailyPeakCost = 0.0;
    double totalDailyOffPeakCost = 0.0;

    double maxUnits = -1.0;
    string highestConsumer = "None";

    cout << "\n========================================================================\n";
    cout << "                      ENERGY CONSUMPTION REPORT                         \n";
    cout << "========================================================================\n";
    cout << left << setw(15) << "Appliance" 
         << setw(14) << "Peak (kWh)" 
         << setw(16) << "Off-Peak (kWh)" 
         << setw(14) << "Total Units" 
         << "Cost/Day\n";
    cout << "------------------------------------------------------------------------\n";

    for (int i = 0; i < count; i++) {
        // Formula: kWh (Units) = (Watts * Hours) / 1000
        double peakUnits = ((list + i)->wattage * (list + i)->peakHours) / 1000.0;
        double offPeakUnits = ((list + i)->wattage * (list + i)->offPeakHours) / 1000.0;
        double applianceTotalUnits = peakUnits + offPeakUnits;

        double peakCost = peakUnits * peakRate;
        double offPeakCost = offPeakUnits * normalRate;
        double applianceTotalCost = peakCost + offPeakCost;

        totalDailyPeakUnits += peakUnits;
        totalDailyOffPeakUnits += offPeakUnits;
        totalDailyPeakCost += peakCost;
        totalDailyOffPeakCost += offPeakCost;

        // Finding high-consumption spike
        if (applianceTotalUnits > maxUnits) {
            maxUnits = applianceTotalUnits;
            highestConsumer = (list + i)->name;
        }

        cout << left << setw(15) << (list + i)->name
             << setw(14) << fixed << setprecision(2) << peakUnits
             << setw(16) << offPeakUnits
             << setw(14) << applianceTotalUnits
             << "Rs. " << applianceTotalCost << "\n";
    }

    double totalDailyUnits = totalDailyPeakUnits + totalDailyOffPeakUnits;
    double totalDailyCost = totalDailyPeakCost + totalDailyOffPeakCost;

    double monthlyUnits = totalDailyUnits * 30;
    double monthlyCost = totalDailyCost * 30;

    cout << "------------------------------------------------------------------------\n";
    cout << "Daily Peak Units         : " << totalDailyPeakUnits << " kWh (Rs. " << totalDailyPeakCost << ")\n";
    cout << "Daily Off-Peak Units     : " << totalDailyOffPeakUnits << " kWh (Rs. " << totalDailyOffPeakCost << ")\n";
    cout << "Total Daily Consumption  : " << totalDailyUnits << " kWh (Units)\n";
    cout << "Estimated Monthly Units  : " << monthlyUnits << " kWh (Units)\n";
    cout << "Estimated Monthly Bill   : Rs. " << monthlyCost << "\n";
    cout << "Highest Load Spike       : " << highestConsumer << " (" << maxUnits << " units/day)\n";

    // Smart Cost-Saving Recommendations
    cout << "\n--- SMART COST-SAVING SUGGESTIONS ---\n";
    bool anyPeak = false;
    for (int i = 0; i < count; i++) {
        if ((list + i)->peakHours > 0 && (list + i)->wattage >= 1000) {
            cout << "* ALERT: Shift '" << (list + i)->name << "' (" << (list + i)->wattage 
                 << "W, used " << (list + i)->peakHours << "h in peak) to Off-Peak hours to save up to 25% on its cost!\n";
            anyPeak = true;
        }
    }
    if (!anyPeak) {
        cout << "* Great job! No heavy appliances are running during peak hours.\n";
    }
    // Extra Credit: Save log to file
    saveReportToFile(list, count, monthlyUnits, monthlyCost, highestConsumer);
}

// 4. File Handling for Extra Credit
void saveReportToFile(Appliance* list, int count, double monthlyUnits, double monthlyCost, string peakAppliance) {
    ofstream outFile("energy_report.txt", ios::app); // Append mode to keep history
    if (outFile.is_open()) {
        outFile << "=== HOUSEHOLD ENERGY LOG ===\n";
        outFile << "Total Appliances Analyzed: " << count << "\n";
        outFile << "Estimated Monthly Units: " << fixed << setprecision(2) << monthlyUnits << " kWh\n";
        outFile << "Estimated Monthly Bill: Rs. " << monthlyCost << "\n";
        outFile << "Highest Spike Appliance: " << peakAppliance << "\n";
        outFile << "-----------------------------\n\n";
        outFile.close();
        cout << "\n[SUCCESS] Report saved to 'energy_report.txt' for historical tracking.\n";
    } else {
        cout << "\n[ERROR] Could not open file to save report.\n";
    }
}

