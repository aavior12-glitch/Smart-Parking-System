//#include <vld.h> // לבדוק אם יש דליפת זיכרון, להוריד בפרויקט הסופי

#include <iostream>
#include "ParkingLot.h"

using namespace std;

// הוספת רכב חדש לחניון
void vehicleEntry(ParkingLot& pl) {
    if (false == pl.ready) {
        cout << "Please load parking data from file first!" << endl;
        return;
    }
    cout << "Enter information of the vehicle just entered the parking lot:" << endl;
    cout << "VEHICLE-TYPE LICENSE-PLATE HH MM DD hh mm ss" << endl;
    cout << "Example: Car FZ18S9UV 2024 11 15 12 30 00" << endl;
    string vehicleInfo = Utils::ReadStringFromCin("Vehicle info: ");
    pl.vehicleEntry(vehicleInfo);
}

// הוצאת רכב מהחניון
void vehicleExit(ParkingLot& pl) {
    if (false == pl.ready) {
        cout << "Please load parking data from file first!" << endl;
        return;
    }
    cout << "Enter information of the vehicle about to leave the parking lot:" << endl;
    cout << "VEHICLE-TYPE LICENSE-PLATE HH MM DD hh mm ss" << endl;
    cout << "Example: Car FZ18S9UV 2024 11 15 12 30 00" << endl;
    string vehicleInfo = Utils::ReadStringFromCin("Vehicle info: ");
    pl.vehicleExit(vehicleInfo);
}

// הצגת מצב החניון הנוכחי (מספר רכבים חונים, מספר מקומות פנויים לכל סוג רכב, זמן חניה מצטבר, וסכום כולל שנאסף עבור כל הרכבים).
void displayStatus(ParkingLot& pl) {
    if (false == pl.ready) {
        cout << "Please load parking data from file first!" << endl;
        return;
    }
    cout << "Time of report (Format: YYYY MM DD hh mm ss)." << endl << "Press enter to choose current time." << endl;
    string timeString = Utils::ReadStringFromCin("Time: ");
    if (timeString.length() == 0) {
        pl.showStatus();
        return;
    }
    time_t timet;
    if (false == Utils::getTimeFromString(timeString, timet)) {
        cout << "Time is not in correct format (YYYY MM DD hh mm ss)!" << endl;
        return;
    }
    pl.showStatus(timet);
}

// שמירת נתוני החניון לקובץ
void saveDataToFile(ParkingLot& pl) {
    if (false == pl.ready) {
        cout << "No parking data to save!" << endl;
        return;
    }
    string fileName = Utils::ReadStringFromCin("Enter file name to save the parking lot: ");
    if (fileName.length() == 0) {
        cout << "File name should not be blank" << endl;
        return;
    }
    pl.save(fileName);
}

// טעינת נתוני החניון מקובץ
void loadDataFromFile(ParkingLot& pl) {
    pl.FreeAllData();
    string fileName = Utils::ReadStringFromCin("Enter file name: ");
    if (fileName.length() == 0) {
        cout << "File name should not be blank" << endl;
        return;
    }
    pl.load(fileName);
}

// main() של התוכנית
int main() {
    ParkingLot pl;
    while (true) {
        cout << endl;
        cout << "MAIN MENU" << endl;
        cout << "1. Vehicle Entry" << endl;
        cout << "2. Vehicle Exit" << endl;
        cout << "3. Display Parking Status" << endl;
        cout << "4. Save Parking Data to File" << endl;
        cout << "5. Load Parking Data from File" << endl;
        cout << "6. Exit" << endl;
        int selection = Utils::ReadIntFromCin("Enter your selection: ", 1, 13);
        cout << endl;
        switch (selection) {
        case 1:
            vehicleEntry(pl);
            break;
        case 2:
            vehicleExit(pl);
            break;
        case 3:
            displayStatus(pl);
            break;
        case 4:
            saveDataToFile(pl);
            break;
        case 5:
            loadDataFromFile(pl);
            break;
        case 6:
            return 0;
            break;
        default:

            break;
        }
    }
}
