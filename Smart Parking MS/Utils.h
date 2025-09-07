#ifndef __UTILS_H__
#define __UTILS_H__

#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include <vector>

using namespace std;

#define UTILS_WHITE_CHARACTERS " \t\n\r\f\v"

// מחלקה זו מכילה פונקציות עזר לפרויקט
class Utils {

public:

    // פונקציות חיתוך מחרוזת - string
    static inline string& rtrim(string& s) {
        s.erase(s.find_last_not_of(UTILS_WHITE_CHARACTERS) + 1);
        return s;
    }
    static inline string& ltrim(string& s) {
        s.erase(0, s.find_first_not_of(UTILS_WHITE_CHARACTERS));
        return s;
    }
    static inline string& trim(string& s) {
        return ltrim(rtrim(s));
    }

    static string& toupper(string& s); // ממיר מחרוזת לאותיות גדולות

    static vector<string> splitStringIntoKeyAndValue(string s, int keyCount); // מפצל מחרוזת למפתחות וערך

    static vector<string> splitString(string s, string delimiter); // מפצל מחרוזת לתת-מחרוזות

    static string intToString(int val, int numLength); // המרה ממספר שלם למחרוזת: אורך המחרוזת == numLength, אפסים ימולאו במידת הצורך

    static string getStringFromTime(time_t time); // מחזיר מחרוזת שמייצגת את הזמן

    static bool getTimeFromString(string strTime, time_t& timet); // מחזיר זמן ממחרוזת

    static int ReadIntFromCin(const string& message, int min, int max); // קורא מספר שלם מהקלט הסטנדרטי

    static string ReadStringFromCin(const string& message); // קורא מחרוזת מהקלט הסטנדרטי ומסיר רווחים מיותרים

};

#endif // __UTILS_H__
