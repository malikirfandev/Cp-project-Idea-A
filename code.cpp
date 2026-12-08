// test
//again test
#include <iostream>
using namespace std;

int main ()
{
    const int MAX_APPLIANCES = 18;
    const int HOURS = 24;
    struct Appliance 
    {
        char name[50];
    double wattage;
    double dailyHours;
    int startHour;
    bool flexible;
    double dailyKWH;
    };
    bool isPeakHour(int hour, int peakStart, int peakEnd)
    {
        if(peakstart < peakEnd)
        return (hour >= peakStart && hour < peakEnd);
    else
    return (hour >= peakStart || hour < peakEnd);
    }
}