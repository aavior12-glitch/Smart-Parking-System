#include "Motorcycle.h"

// מחזיר את תשלום החניה לאופנוע
long long Motorcycle::getParkingFee(time_t exitTime) {
	long long fee;
	fee = getParkingHours(exitTime);
	if (fee <= 0)
		return 0;
	return fee * PARKING_FEE_MOTORCYCLE;
}

