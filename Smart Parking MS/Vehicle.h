#ifndef __VEHICLE_H__
#define __VEHICLE_H__

#include <iostream>
#include <sstream>
#include <string>
#include "Utils.h"

enum VehicleType { TypeUndefined, TypeCar, TypeMotorcycle, TypeTruck };

#define PARKING_FEE_CAR 5
#define PARKING_FEE_MOTORCYCLE 1
#define PARKING_FEE_TRUCK 100

// זו המחלקה הבסיסית עבור רכב, אופנוע, ומשאית
class Vehicle {

public:

	VehicleType type;
	std::string licensePlate;
	time_t entryTime;
	time_t exitTime;

	Vehicle() {
		type = TypeUndefined;
		licensePlate = "";
		entryTime = 0;
		exitTime = 0;
	}

	long long getParkingHours(time_t exitTime);
	virtual long long getParkingFee(time_t exitTime) { return 0; };

};

#endif // __VEHICLE_H__
