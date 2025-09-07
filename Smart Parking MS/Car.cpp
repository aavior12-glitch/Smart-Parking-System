#include "Car.h"

// Return parking fee for a car
long long Car::getParkingFee(time_t exitTime) {
	long long fee;
	fee = getParkingHours(exitTime);
	if (fee <= 0)
		return 0;
	return fee * PARKING_FEE_CAR;
}
