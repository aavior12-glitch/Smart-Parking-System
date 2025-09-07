#include "Truck.h"

// מחזיר את תשלום החניה למשאית
long long Truck::getParkingFee(time_t exitTime) {
	long long fee;
	fee = getParkingHours(exitTime);
	if (fee <= 0)
		return 0;
	return fee * PARKING_FEE_TRUCK;
}
