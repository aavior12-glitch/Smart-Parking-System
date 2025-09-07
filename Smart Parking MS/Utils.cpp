#include "Utils.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

// ממיר מחרוזת לאותיות גדולות
string& Utils::toupper(string& s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = std::toupper(s[i]);
    }
    return s;
}

// ממיר מספר שלם למחרוזת עם אפסים משמאל בהתאם לאורך המבוקש
// מחזיר: מחרוזת בפורמט המבוקש
string Utils::intToString(int val, int numLength) {
    if ((numLength < 1) || (numLength > 9)) return "";
    char strFormat[5] = "%00d";
    strFormat[2] = strFormat[2] + (char)numLength;
    char strBuf[10];
    snprintf(strBuf, numLength + 1, strFormat, val);
    return strBuf;
}

// מפצל מחרוזת לווקטור של מפתחות וערך
// 
vector<string> Utils::splitStringIntoKeyAndValue(string s, int keyCount) {
    vector<string> res;
    string token = ""; // תת-השרשרת הנוכחית של s. כל תו יתווסף לתוך תת-השרשרת עד שנמצא רווח. כאשר תת-השרשרת מסתיימת, היא תתווסף לרשימה 'res'. אז תתחיל תת-שרשרת חדשה משרשרת ריקה ""
    s = trim(s);
    for (int i = 0; i < s.size(); i++) { // עובר על כל תו במחרוזת הקלט
        bool isNewToken = true; // false: הוספת תו לתת-השרשרת הנוכחית | true: תת-השרשרת הנוכחית הושלמה
        if (keyCount <= 0) {
            isNewToken = false; // כל המפתחות נמצאו, תו זה שייך לתת-השרשרת האחרונה (אשר נקראת 'value')
        }
        else {
            if (s[i] != ' ') {
                isNewToken = false; // התו אינו רווח, נוסיף אותו לתת-השרשרת הנוכחית (אם התו הוא רווח, זו סוף תת-השרשרת)
            }
        }
        if (isNewToken) { // תת-השרשרת הנוכחית הושלמה
            if (token.size() > 0) { // מוודא שתת-השרשרת אינה ריקה (אם יש רווחים רציפים במחרוזת, יהיו תתי-שרשראות ריקות)
                res.push_back(toupper(trim(token))); // שומר את תת-השרשרת הלא ריקה לרשימת 'res'. תת-השרשרת היא מפתח. מפתחות צריכים להיות באותיות גדולות להשוואת מחרוזות
                token = ""; // מתחיל תת-שרשרת חדשה
                keyCount--;
            }
        }
        else { // תת-השרשרת הנוכחית לא הושלמה, נוסיף את התו לסוף תת-השרשרת
            token += s[i];
        }
    }
    // כאשר הלולאה מסתיימת, ייתכן שיש תת-שרשרת המכילה את כל התווים האחרונים במחרוזת s
    if (keyCount > 0) { // אם מספר המפתחות הנדרש לא נמצא, תת-השרשרת האחרונה היא מפתח חדש
        res.push_back(toupper(trim(token))); // תת-השרשרת האחרונה היא מפתח. מפתחות צריכים להיות באותיות גדולות להשוואת מחרוזות
    }
    else { // כל המפתחות נמצאו, תת-השרשרת האחרונה היא הערך
        res.push_back(trim(token));// תת-השרשרת האחרונה היא הערך. הערך צריך להיות באותיות גדולות להשוואת מחרוזות
    }
    return res;
}

// מחזיר מחרוזת המייצגת את הזמן
// פורמט: YYYY MM DD hh mm ss
string Utils::getStringFromTime(time_t timet) {
    struct tm timeinfo;
    if (0 == localtime_s(&timeinfo, &timet)) { // ממיר timet (מבנה time_t) ל-timeinfo (מבנה tm). 0 אומר שאין שגיאה
       
        stringstream ss;
        ss << Utils::intToString(timeinfo.tm_year + 1900, 4) << " " << Utils::intToString(timeinfo.tm_mon + 1, 2) << " " << Utils::intToString(timeinfo.tm_mday, 2) << " " << Utils::intToString(timeinfo.tm_hour, 2) << " " << Utils::intToString(timeinfo.tm_min, 2) << " " << Utils::intToString(timeinfo.tm_sec, 2);
        return ss.str();
    }
    else {
        return ""; // לא ניתן להמיר timet (מבנה time_t) ל-timeinfo (מבנה tm)
    }
}

// מקבל ערך זמן ממחרוזת, בודק אם הזמן הוא תאריך ושעה תקינים
bool Utils::getTimeFromString(string strTime, time_t& timet) {
     istringstream iss(strTime); 
    int year = -1;
    int month = -1;
    int day = -1;
    int hour = -1;
    int minute = -1;
    int second = -1;
    iss >> year >> month >> day >> hour >> minute >> second; // קריאה של שנה-חודש-יום-שעה-דקה-שניה מ-strTime (כמו cin)
    if ((year < 1900) || (month < 1) || (day < 1) || (hour < 0) || (minute < 0) || (year > 2100) || (month > 12) || (day > 31) || (hour > 23) || (minute > 59) || (second > 59))
        return false; // בדיקת ערך קלט נכשלה, מחזיר false
    year = year - 1900; // השנה תישמר במבנה tm. עם מבנה tm, הספירה היא מ-1900, לכן צריך להחסיר 1900 מהשנה.
    month = month - 1; // חודשים מאז ינואר
    struct tm t = { 0 };
    t.tm_year = year;
    t.tm_mon = month;
    t.tm_mday = day;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = second;
    t.tm_isdst = -1;
    time_t input_time = mktime(&t); // המרת מבנה tm למבנה time_t (שלב 2)
    if (0 != localtime_s(&t, &input_time)) // המרה ממבנה time_t בחזרה למבנה tm כדי לוודא את התוצאה (שלב 3)
        return false;
    if ((year != t.tm_year) || (month != t.tm_mon) || (day != t.tm_mday) || (hour != t.tm_hour) || (minute != t.tm_min) || (second != t.tm_sec))
        return false;
    timet = input_time; // הכל תקין
    return true;
}

// קורא מספר שלם מהקלט בטווח מסוים
// מחזיר את הערך אם תקין, או -1 אם הערך שגוי
int Utils::ReadIntFromCin(const string& message, int min, int max) {
    int val;
    cout << message;
    cin >> val;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(4096, '\n');
        cout << "You entered an invalid value" << endl;
        return -1;
    }
    else {
        cin.ignore(4096, '\n'); // מסיר את ה-enter, cin משאיר תו enter אחרי קריאת מספר
    }
    if ((val < min) || (val > max)) {
        cout << "You entered an invalid value" << endl;
        return -1;
    }
    return val;
}

// קורא מחרוזת מהקלט ומסיר רווחים מיותרים
string Utils::ReadStringFromCin(const string& message) {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(4096, '\n');
    }
    string val;
    cout << message;
    getline(cin, val);
    val = trim(val);
    return val;
}
