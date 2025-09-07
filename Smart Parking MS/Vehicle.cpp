#include "Vehicle.h"

// מחזיר את זמן החניה של הרכב
// מעגל את זמן החניה לשעה הקרובה ביותר
// מחזיר -1 אם זמן היציאה הוא לפני זמן הכניסה
long long Vehicle::getParkingHours(time_t tExit) {
	long long diff = (long long)difftime(tExit, entryTime);
	if (diff < 0)
		// שגיאה: זמן היציאה לפני זמן הכניסה
		return -1;
	if (diff == 0)
		// 0 שניות => מחייב 1 שעת חניה
		return 1;
	return (diff - 1) / 3600 + 1; // 1..3600 = שעת חניה 1, 3601..7200 = 2 שעות חניה...
}
